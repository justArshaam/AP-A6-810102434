#include "models/FootballCup.hpp"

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