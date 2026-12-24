#ifndef RPS_CUP_HPP
#define RPS_CUP_HPP

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "models/Cup.hpp"
#include "strategies/RpsStrategy.hpp"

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

    void set_strategy(const std::string &username, RpsStrategyConfig config);
    bool is_player_eliminated(const std::string &username) const;
    void mark_player_eliminated(const std::string &username);

protected:
    void trim_participants(std::size_t target_size) override;
    std::vector<Match *> create_initial_matches(
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) override;
    void on_match_completed(const Match &finished_match) override;
    std::string extract_champion(const Match &final_match) const override;
    Match *create_next_match(
        const Match &left_match,
        const Match &right_match,
        int next_level,
        int next_bracket_pos,
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) override;

private:
    std::vector<std::string> registered_players_;
    std::unordered_set<std::string> registered_player_set_;
    std::unordered_map<std::string, RpsStrategyConfig> strategies_;
    std::unordered_set<std::string> eliminated_players_;
};

#endif