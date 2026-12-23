#include "models/RpsCup.hpp"

RpsCup::RpsCup(int id, int tournament_id)
    : Cup(id, tournament_id) {}

GameType RpsCup::get_game_type() const
{
    return GameType::RPS;
}

std::size_t RpsCup::get_participant_count() const
{
    return 0;
}