#ifndef RPS_CUP_HPP
#define RPS_CUP_HPP

#include "models/Cup.hpp"

class RpsCup : public Cup
{
public:
    RpsCup(int id, int tournament_id);

    GameType get_game_type() const override;
    std::size_t get_participant_count() const override;
};

#endif