#include "core/UTournamentSystem.hpp"

#include <algorithm>
#include <utility>
#include <vector>

#include "exceptions/Exceptions.hpp"
#include "models/FootballMatch.hpp"

UTournamentSystem::UTournamentSystem(std::unordered_map<std::string, User> users)
    : users_(std::move(users)),
      current_user_(nullptr),
      id_generator_() {}

bool UTournamentSystem::is_logged_in() const
{
    return current_user_ != nullptr;
}

const User *UTournamentSystem::get_current_user() const
{
    return current_user_;
}

void UTournamentSystem::login(const std::string &username, const std::string &password)
{
    ensure_logged_out();

    const User &user = find_user(username);
    if (!user.verify_password(password))
    {
        throw PermissionDeniedException();
    }

    current_user_ = &user;
}

void UTournamentSystem::logout()
{
    ensure_logged_in();
    current_user_ = nullptr;
}

void UTournamentSystem::create_tournament(
    const std::string &name,
    bool has_football,
    bool has_rps)
{
    ensure_admin();

    if (!has_football && !has_rps)
    {
        throw BadRequestException();
    }

    if (tournament_names_.find(name) != tournament_names_.end())
    {
        throw BadRequestException();
    }

    int tournament_id = id_generator_.next();
    auto tournament = std::make_unique<Tournament>(tournament_id, name);

    if (has_football)
    {
        int cup_id = id_generator_.next();
        Cup *cup = tournament->add_football_cup(cup_id);
        cups_by_id_[cup_id] = cup;
    }

    if (has_rps)
    {
        int cup_id = id_generator_.next();
        Cup *cup = tournament->add_rps_cup(cup_id);
        cups_by_id_[cup_id] = cup;
    }

    tournament_names_.insert(name);
    tournaments_.emplace(tournament_id, std::move(tournament));
}

void UTournamentSystem::start_tournament(int tournament_id)
{
    ensure_admin();

    Tournament &tournament = find_tournament(tournament_id);

    if (tournament.get_state() != TournamentState::REGISTRATION)
    {
        throw BadRequestException();
    }

    tournament.set_state(TournamentState::RUNNING);
    tournament.reject_all_pending_invitations();

    for (const auto &cup : tournament.get_cups())
    {
        std::vector<Match *> created = cup->start(id_generator_, users_);
        for (Match *match : created)
        {
            matches_by_id_[match->get_id()] = match;
        }
    }

    tournament.update_finished_state();
}

void UTournamentSystem::create_team(int tournament_id, const std::string &name)
{
    ensure_player();

    Tournament &tournament = find_tournament(tournament_id);

    if (tournament.get_state() != TournamentState::REGISTRATION ||
        !tournament.has_football_cup() ||
        tournament.has_team_name(name))
    {
        throw BadRequestException();
    }

    int team_id = id_generator_.next();
    Team *team = tournament.add_team(team_id, name, current_user_->get_username());
    teams_by_id_[team_id] = team;
}

void UTournamentSystem::invite(int team_id, const std::string &target_username)
{
    ensure_player();

    Team &team = find_team(team_id);
    const User &target = find_user(target_username);

    if (!team.is_captain(current_user_->get_username()))
    {
        throw PermissionDeniedException();
    }

    Tournament &tournament = find_tournament(team.get_tournament_id());

    if (tournament.get_state() != TournamentState::REGISTRATION ||
        !tournament.has_football_cup() ||
        team.is_full() ||
        target.is_admin() ||
        team.is_captain(target_username) ||
        tournament.has_player_in_any_team(target_username) ||
        tournament.has_pending_invitation(team_id, target_username))
    {
        throw BadRequestException();
    }

    int invitation_id = id_generator_.next();
    Invitation *invitation = tournament.add_invitation(invitation_id, team_id, target_username);
    invitations_by_id_[invitation_id] = invitation;
}

void UTournamentSystem::accept_invitation(int invitation_id)
{
    ensure_player();

    Invitation &invitation = find_invitation(invitation_id);

    if (invitation.get_receiver() != current_user_->get_username())
    {
        throw PermissionDeniedException();
    }

    Tournament &tournament = find_tournament(invitation.get_tournament_id());
    Team &team = find_team(invitation.get_team_id());

    if (!invitation.is_pending() ||
        tournament.get_state() != TournamentState::REGISTRATION ||
        team.is_full() ||
        tournament.has_player_in_any_team(current_user_->get_username()))
    {
        throw BadRequestException();
    }

    team.add_member(current_user_->get_username());
    invitation.accept();
    tournament.reject_other_pending_invitations_for_player(
        current_user_->get_username(),
        invitation_id);

    if (team.is_full())
    {
        tournament.reject_pending_invitations_for_team(team.get_id());
    }
}

void UTournamentSystem::reject_invitation(int invitation_id)
{
    ensure_player();

    Invitation &invitation = find_invitation(invitation_id);

    if (invitation.get_receiver() != current_user_->get_username())
    {
        throw PermissionDeniedException();
    }

    if (!invitation.is_pending())
    {
        throw BadRequestException();
    }

    invitation.reject();
}

void UTournamentSystem::register_in_cup(int cup_id, std::optional<int> team_id)
{
    ensure_player();

    Cup &cup = find_cup(cup_id);
    Tournament &tournament = find_tournament(cup.get_tournament_id());

    if (cup.get_game_type() == GameType::FOOTBALL)
    {
        register_football_team(tournament, static_cast<FootballCup &>(cup), team_id);
    }
    else
    {
        register_rps_player(tournament, static_cast<RpsCup &>(cup));
    }
}

void UTournamentSystem::set_lineup(
    int match_id,
    const std::string &starter1,
    const std::string &starter2,
    const std::string &substitute)
{
    ensure_player();

    Match &match = find_match(match_id);
    find_user(starter1);
    find_user(starter2);
    find_user(substitute);

    if (match.get_game_type() != GameType::FOOTBALL)
    {
        throw BadRequestException();
    }

    FootballMatch &football_match = static_cast<FootballMatch &>(match);
    Team *team = football_match.find_team_by_captain(current_user_->get_username());
    if (team == nullptr)
    {
        throw PermissionDeniedException();
    }

    if (!football_match.is_pending())
    {
        throw BadRequestException();
    }

    if (starter1 == starter2 ||
        starter1 == substitute ||
        starter2 == substitute ||
        !team->has_member(starter1) ||
        !team->has_member(starter2) ||
        !team->has_member(substitute))
    {
        throw BadRequestException();
    }

    football_match.set_lineup(
        team->get_id(),
        FootballLineup{starter1, starter2, substitute});
}

void UTournamentSystem::set_strategy(int tournament_id, RpsStrategyConfig config)
{
    ensure_player();

    Tournament &tournament = find_tournament(tournament_id);
    RpsCup *rps_cup = tournament.get_rps_cup();

    if (rps_cup == nullptr)
    {
        throw BadRequestException();
    }

    const std::string &username = current_user_->get_username();

    if (!rps_cup->has_player_registered(username))
    {
        throw NotFoundException();
    }

    if (rps_cup->is_terminal() || rps_cup->is_player_eliminated(username))
    {
        throw BadRequestException();
    }

    rps_cup->set_strategy(username, std::move(config));
}

void UTournamentSystem::start_match(int match_id)
{
    ensure_admin();

    Match &match = find_match(match_id);
    Tournament &tournament = find_tournament(match.get_tournament_id());

    if (tournament.get_state() != TournamentState::RUNNING || !match.is_pending())
    {
        throw BadRequestException();
    }

    match.play();

    Cup &cup = find_cup(match.get_cup_id());
    Match *next_match = cup.handle_match_finished(match, id_generator_, users_);
    if (next_match != nullptr)
    {
        matches_by_id_[next_match->get_id()] = next_match;
    }

    tournament.update_finished_state();
}

std::vector<const Tournament *> UTournamentSystem::get_tournaments(bool mine_only) const
{
    ensure_logged_in();

    std::vector<const Tournament *> result;
    bool filter_for_player = mine_only && current_user_->is_player();
    const std::string &username = current_user_->get_username();

    for (const auto &[id, tournament] : tournaments_)
    {
        (void)id;
        if (!filter_for_player || is_player_participating_in_tournament(*tournament, username))
        {
            result.push_back(tournament.get());
        }
    }

    return result;
}

std::vector<const Cup *> UTournamentSystem::get_cups(int tournament_id) const
{
    ensure_logged_in();

    const Tournament &tournament = find_tournament(tournament_id);
    std::vector<const Cup *> result;
    result.reserve(tournament.get_cups().size());

    for (const auto &cup : tournament.get_cups())
    {
        result.push_back(cup.get());
    }

    std::sort(result.begin(), result.end(), [](const Cup *a, const Cup *b)
              { return a->get_id() < b->get_id(); });

    return result;
}

std::vector<ParticipantInfo> UTournamentSystem::get_participants(int cup_id) const
{
    ensure_admin();

    const Cup &cup = find_cup(cup_id);
    return cup.get_participants_info();
}

std::vector<const Team *> UTournamentSystem::get_teams(int tournament_id) const
{
    ensure_logged_in();

    const Tournament &tournament = find_tournament(tournament_id);
    std::vector<const Team *> result;
    result.reserve(tournament.get_teams().size());

    for (const auto &[id, team] : tournament.get_teams())
    {
        (void)id;
        result.push_back(team.get());
    }

    return result;
}

std::vector<InvitationInfo> UTournamentSystem::get_invitations(int tournament_id) const
{
    ensure_player();

    const Tournament &tournament = find_tournament(tournament_id);
    const std::string &username = current_user_->get_username();
    std::vector<InvitationInfo> result;

    for (const auto &[id, invitation] : tournament.get_invitations())
    {
        (void)id;
        if (!invitation->is_pending() || invitation->get_receiver() != username)
        {
            continue;
        }

        const Team *team = tournament.find_team(invitation->get_team_id());
        result.push_back(InvitationInfo{
            invitation->get_id(),
            team->get_id(),
            team->get_name(),
            team->get_captain(),
            invitation->get_state()});
    }

    return result;
}

std::vector<const Match *> UTournamentSystem::get_matches(int cup_id) const
{
    ensure_logged_in();

    const Cup &cup = find_cup(cup_id);
    std::vector<const Match *> result;
    result.reserve(cup.get_matches().size());

    for (const auto &match : cup.get_matches())
    {
        result.push_back(match.get());
    }

    std::sort(result.begin(), result.end(), [](const Match *a, const Match *b)
              {
        if (a->get_level() != b->get_level()) {
            return a->get_level() < b->get_level();
        }
        if (a->get_bracket_pos() != b->get_bracket_pos()) {
            return a->get_bracket_pos() < b->get_bracket_pos();
        }
        return a->get_id() < b->get_id(); });

    return result;
}

const Match *UTournamentSystem::get_match_result(int match_id) const
{
    ensure_logged_in();

    const Match &match = find_match(match_id);
    if (!match.is_finished())
    {
        return nullptr;
    }

    return &match;
}

bool UTournamentSystem::is_player_participating_in_tournament(
    const Tournament &tournament,
    const std::string &username)
{
    for (const auto &cup : tournament.get_cups())
    {
        if (cup->has_player_registered(username))
        {
            return true;
        }
    }
    return false;
}

void UTournamentSystem::register_football_team(
    Tournament &tournament,
    FootballCup &cup,
    std::optional<int> team_id)
{
    if (!team_id.has_value())
    {
        throw BadRequestException();
    }

    Team &team = find_team(*team_id);

    if (!team.is_captain(current_user_->get_username()))
    {
        throw PermissionDeniedException();
    }

    if (tournament.get_state() != TournamentState::REGISTRATION ||
        team.get_tournament_id() != tournament.get_id() ||
        !team.is_full() ||
        cup.has_team(team.get_id()) ||
        cup.has_any_member_registered(team))
    {
        throw BadRequestException();
    }

    cup.register_team(&team);
}

void UTournamentSystem::register_rps_player(Tournament &tournament, RpsCup &cup)
{
    if (tournament.get_state() != TournamentState::REGISTRATION ||
        cup.has_player_registered(current_user_->get_username()))
    {
        throw BadRequestException();
    }

    cup.register_player(current_user_->get_username());
}

void UTournamentSystem::ensure_logged_in() const
{
    if (current_user_ == nullptr)
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_logged_out() const
{
    if (current_user_ != nullptr)
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_admin() const
{
    ensure_logged_in();
    if (!current_user_->is_admin())
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_player() const
{
    ensure_logged_in();
    if (!current_user_->is_player())
    {
        throw PermissionDeniedException();
    }
}

const User &UTournamentSystem::find_user(const std::string &username) const
{
    auto it = users_.find(username);
    if (it == users_.end())
    {
        throw NotFoundException();
    }
    return it->second;
}

Tournament &UTournamentSystem::find_tournament(int tournament_id)
{
    auto it = tournaments_.find(tournament_id);
    if (it == tournaments_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Tournament &UTournamentSystem::find_tournament(int tournament_id) const
{
    auto it = tournaments_.find(tournament_id);
    if (it == tournaments_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

Cup &UTournamentSystem::find_cup(int cup_id)
{
    auto it = cups_by_id_.find(cup_id);
    if (it == cups_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Cup &UTournamentSystem::find_cup(int cup_id) const
{
    auto it = cups_by_id_.find(cup_id);
    if (it == cups_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

Team &UTournamentSystem::find_team(int team_id)
{
    auto it = teams_by_id_.find(team_id);
    if (it == teams_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Team &UTournamentSystem::find_team(int team_id) const
{
    auto it = teams_by_id_.find(team_id);
    if (it == teams_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

Invitation &UTournamentSystem::find_invitation(int invitation_id)
{
    auto it = invitations_by_id_.find(invitation_id);
    if (it == invitations_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

Match &UTournamentSystem::find_match(int match_id)
{
    auto it = matches_by_id_.find(match_id);
    if (it == matches_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Match &UTournamentSystem::find_match(int match_id) const
{
    auto it = matches_by_id_.find(match_id);
    if (it == matches_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}