#ifndef RPS_MATCH_HPP
#define RPS_MATCH_HPP

#include <string>
#include <unordered_map>

#include "models/Match.hpp"
#include "strategies/RpsStrategy.hpp"

class RpsMatch : public Match
{
public:
    RpsMatch(
        int id,
        int cup_id,
        int tournament_id,
        int level,
        int bracket_pos,
        std::string left_player,
        int left_entry_number,
        std::string right_player,
        int right_entry_number,
        const std::unordered_map<std::string, RpsStrategyConfig> &strategies);

    GameType get_game_type() const override;
    std::string get_left_display() const override;
    std::string get_right_display() const override;
    void play() override;

    const std::string &get_left_player() const;
    const std::string &get_right_player() const;
    const std::string &get_winner_player() const;
    const std::string &get_loser_player() const;

private:
    RpsStrategyConfig resolve_strategy_config(const std::string &username) const;

    std::string left_player_;
    int left_entry_number_;
    std::string right_player_;
    int right_entry_number_;
    const std::unordered_map<std::string, RpsStrategyConfig> &strategies_;

    std::string winner_player_;
    std::string loser_player_;
};

#endif