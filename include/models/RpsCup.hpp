#ifndef RPS_CUP_HPP
#define RPS_CUP_HPP

#include <string>
#include <unordered_set>
#include <vector>

#include "models/Cup.hpp"

class RpsCup : public Cup
{
public:
    RpsCup(int id, int tournament_id);

    GameType get_game_type() const override;
    std::size_t get_participant_count() const override;
    bool has_player_registered(const std::string &username) const override;
    std::vector<ParticipantInfo> get_participants_info() const override;

    void register_player(const std::string &username);
    const std::vector<std::string> &get_registered_players() const;

private:
    std::vector<std::string> registered_players_;
    std::unordered_set<std::string> registered_player_set_;
};

#endif