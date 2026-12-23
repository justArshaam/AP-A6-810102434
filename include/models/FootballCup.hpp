#ifndef FOOTBALL_CUP_HPP
#define FOOTBALL_CUP_HPP

#include "models/Cup.hpp"

class FootballCup : public Cup
{
public:
    FootballCup(int id, int tournament_id);

    GameType get_game_type() const override;
    std::size_t get_participant_count() const override;
};

#endif