#include "models/Tournament.hpp"

#include <utility>

#include "core/Constants.hpp"

Tournament::Tournament(int id, std::string name)
    : id_(id),
      name_(std::move(name)),
      state_(TournamentState::REGISTRATION),
      football_cup_(nullptr),
      rps_cup_(nullptr) {}

int Tournament::get_id() const
{
    return id_;
}

const std::string &Tournament::get_name() const
{
    return name_;
}

TournamentState Tournament::get_state() const
{
    return state_;
}

void Tournament::set_state(TournamentState state)
{
    state_ = state;
}

void Tournament::update_finished_state()
{
    for (const auto &cup : cups_)
    {
        if (!cup->is_terminal())
        {
            return;
        }
    }
    state_ = TournamentState::FINISHED;
}

Cup *Tournament::add_football_cup(int cup_id)
{
    auto cup = std::make_unique<FootballCup>(cup_id, id_);
    football_cup_ = cup.get();
    cups_.push_back(std::move(cup));
    return football_cup_;
}

Cup *Tournament::add_rps_cup(int cup_id)
{
    auto cup = std::make_unique<RpsCup>(cup_id, id_);
    rps_cup_ = cup.get();
    cups_.push_back(std::move(cup));
    return rps_cup_;
}

bool Tournament::has_football_cup() const
{
    return football_cup_ != nullptr;
}

bool Tournament::has_rps_cup() const
{
    return rps_cup_ != nullptr;
}

FootballCup *Tournament::get_football_cup()
{
    return football_cup_;
}

const FootballCup *Tournament::get_football_cup() const
{
    return football_cup_;
}

RpsCup *Tournament::get_rps_cup()
{
    return rps_cup_;
}

const RpsCup *Tournament::get_rps_cup() const
{
    return rps_cup_;
}

const std::vector<std::unique_ptr<Cup>> &Tournament::get_cups() const
{
    return cups_;
}

std::string Tournament::format_cups() const
{
    std::string result;
    for (std::size_t i = 0; i < cups_.size(); ++i)
    {
        if (i > 0)
        {
            result += Constants::CSV_DELIMITER;
        }
        result += to_string(cups_[i]->get_game_type());
    }
    return result;
}

bool Tournament::has_team_name(const std::string &name) const
{
    return team_names_.find(name) != team_names_.end();
}

bool Tournament::has_player_in_any_team(const std::string &username) const
{
    for (const auto &[team_id, team] : teams_)
    {
        (void)team_id;
        if (team->has_member(username))
        {
            return true;
        }
    }
    return false;
}

Team *Tournament::add_team(
    int team_id,
    const std::string &name,
    const std::string &captain_username)
{
    auto team = std::make_unique<Team>(team_id, id_, name, captain_username);
    Team *ptr = team.get();
    team_names_.insert(name);
    teams_.emplace(team_id, std::move(team));
    return ptr;
}

Team *Tournament::find_team(int team_id)
{
    auto it = teams_.find(team_id);
    if (it == teams_.end())
    {
        return nullptr;
    }
    return it->second.get();
}

const Team *Tournament::find_team(int team_id) const
{
    auto it = teams_.find(team_id);
    if (it == teams_.end())
    {
        return nullptr;
    }
    return it->second.get();
}

const std::map<int, std::unique_ptr<Team>> &Tournament::get_teams() const
{
    return teams_;
}

bool Tournament::has_pending_invitation(int team_id, const std::string &username) const
{
    for (const auto &[inv_id, inv] : invitations_)
    {
        (void)inv_id;
        if (inv->is_pending() &&
            inv->get_team_id() == team_id &&
            inv->get_receiver() == username)
        {
            return true;
        }
    }
    return false;
}

Invitation *Tournament::add_invitation(
    int invitation_id,
    int team_id,
    const std::string &receiver_username)
{
    auto invitation = std::make_unique<Invitation>(
        invitation_id,
        id_,
        team_id,
        receiver_username);
    Invitation *ptr = invitation.get();
    invitations_.emplace(invitation_id, std::move(invitation));
    return ptr;
}

const std::map<int, std::unique_ptr<Invitation>> &Tournament::get_invitations() const
{
    return invitations_;
}

void Tournament::reject_other_pending_invitations_for_player(
    const std::string &username,
    int excluded_invitation_id)
{
    for (auto &[inv_id, inv] : invitations_)
    {
        if (inv_id != excluded_invitation_id &&
            inv->is_pending() &&
            inv->get_receiver() == username)
        {
            inv->reject();
        }
    }
}

void Tournament::reject_pending_invitations_for_team(int team_id)
{
    for (auto &[inv_id, inv] : invitations_)
    {
        (void)inv_id;
        if (inv->is_pending() && inv->get_team_id() == team_id)
        {
            inv->reject();
        }
    }
}

void Tournament::reject_all_pending_invitations()
{
    for (auto &[inv_id, inv] : invitations_)
    {
        (void)inv_id;
        if (inv->is_pending())
        {
            inv->reject();
        }
    }
}