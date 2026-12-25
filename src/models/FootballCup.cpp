#include "models/FootballCup.hpp"

#include <memory>
#include <string>
#include <utility>

#include "core/Constants.hpp"
#include "models/FootballMatch.hpp"

FootballCup::FootballCup(int id, int tournament_id)
    : Cup(id, tournament_id) {}

GameType FootballCup::get_game_type() const
{
    return GameType::FOOTBALL;
}

std::size_t FootballCup::get_participant_count() const
{
    return registered_teams_.size();
}

bool FootballCup::has_player_registered(const std::string &username) const
{
    return registered_players_.find(username) != registered_players_.end();
}

std::vector<ParticipantInfo> FootballCup::get_participants_info() const
{
    std::vector<ParticipantInfo> result;
    result.reserve(registered_teams_.size());
    for (std::size_t i = 0; i < registered_teams_.size(); ++i)
    {
        result.push_back({static_cast<int>(i + 1), registered_teams_[i]->get_name()});
    }
    return result;
}

bool FootballCup::has_team(int team_id) const
{
    return registered_team_ids_.find(team_id) != registered_team_ids_.end();
}

bool FootballCup::has_any_member_registered(const Team &team) const
{
    for (const std::string &member : team.get_members())
    {
        if (has_player_registered(member))
        {
            return true;
        }
    }
    return false;
}

void FootballCup::register_team(Team *team)
{
    registered_teams_.push_back(team);
    registered_team_ids_.insert(team->get_id());
    for (const std::string &member : team->get_members())
    {
        registered_players_.insert(member);
    }
    team->set_registered(true);
}

const std::vector<Team *> &FootballCup::get_registered_teams() const
{
    return registered_teams_;
}

void FootballCup::trim_participants(std::size_t target_size)
{
    while (registered_teams_.size() > target_size)
    {
        Team *removed = registered_teams_.back();
        registered_teams_.pop_back();
        registered_team_ids_.erase(removed->get_id());
        for (const std::string &member : removed->get_members())
        {
            registered_players_.erase(member);
        }
        removed->set_registered(false);
    }
}

std::vector<Match *> FootballCup::create_initial_matches(
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    std::vector<Match *> created;
    std::size_t match_count = registered_teams_.size() / 2;
    created.reserve(match_count);

    for (std::size_t i = 0; i < match_count; ++i)
    {
        Team *left_team = registered_teams_[2 * i];
        Team *right_team = registered_teams_[2 * i + 1];
        int left_entry = static_cast<int>(2 * i + 1);
        int right_entry = static_cast<int>(2 * i + 2);
        int match_id = id_generator.next();

        auto match = std::make_unique<FootballMatch>(
            match_id,
            get_id(),
            get_tournament_id(),
            Constants::INITIAL_LEVEL,
            static_cast<int>(i + 1),
            left_team,
            left_entry,
            right_team,
            right_entry,
            users);
        created.push_back(add_match(std::move(match)));
    }

    return created;
}

std::string FootballCup::extract_champion(const Match &final_match) const
{
    const auto &football_match = static_cast<const FootballMatch &>(final_match);
    return std::to_string(football_match.get_winner_team()->get_id());
}

Match *FootballCup::create_next_match(
    const Match &left_match,
    const Match &right_match,
    int next_level,
    int next_bracket_pos,
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    const auto &left_fb = static_cast<const FootballMatch &>(left_match);
    const auto &right_fb = static_cast<const FootballMatch &>(right_match);
    int match_id = id_generator.next();

    auto match = std::make_unique<FootballMatch>(
        match_id,
        get_id(),
        get_tournament_id(),
        next_level,
        next_bracket_pos,
        left_fb.get_winner_team(),
        left_fb.get_winner_entry_number(),
        right_fb.get_winner_team(),
        right_fb.get_winner_entry_number(),
        users);
    return add_match(std::move(match));
}