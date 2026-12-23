#include "models/RpsCup.hpp"

RpsCup::RpsCup(int id, int tournament_id)
    : Cup(id, tournament_id) {}

GameType RpsCup::get_game_type() const
{
    return GameType::RPS;
}

std::size_t RpsCup::get_participant_count() const
{
    return registered_players_.size();
}

bool RpsCup::has_player_registered(const std::string &username) const
{
    return registered_player_set_.find(username) != registered_player_set_.end();
}

std::vector<ParticipantInfo> RpsCup::get_participants_info() const
{
    std::vector<ParticipantInfo> result;
    result.reserve(registered_players_.size());
    for (std::size_t i = 0; i < registered_players_.size(); ++i)
    {
        result.push_back({static_cast<int>(i + 1), registered_players_[i]});
    }
    return result;
}

void RpsCup::register_player(const std::string &username)
{
    registered_players_.push_back(username);
    registered_player_set_.insert(username);
}

const std::vector<std::string> &RpsCup::get_registered_players() const
{
    return registered_players_;
}