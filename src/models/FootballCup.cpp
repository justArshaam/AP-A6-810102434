#include "models/FootballCup.hpp"

FootballCup::FootballCup(int id, int tournament_id)
    : Cup(id, tournament_id) {}

GameType FootballCup::get_game_type() const
{
    return GameType::FOOTBALL;
}

std::size_t FootballCup::get_participant_count() const
{
    return 0;
}