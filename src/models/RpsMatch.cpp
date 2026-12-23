#include "models/RpsMatch.hpp"

#include <optional>
#include <utility>

#include "core/Constants.hpp"

RpsMatch::RpsMatch(
    int id,
    int cup_id,
    int tournament_id,
    int level,
    int bracket_pos,
    std::string left_player,
    int left_entry_number,
    std::string right_player,
    int right_entry_number,
    const std::unordered_map<std::string, RpsStrategyConfig> &strategies)
    : Match(id, cup_id, tournament_id, level, bracket_pos),
      left_player_(std::move(left_player)),
      left_entry_number_(left_entry_number),
      right_player_(std::move(right_player)),
      right_entry_number_(right_entry_number),
      strategies_(strategies) {}

GameType RpsMatch::get_game_type() const
{
    return GameType::RPS;
}

std::string RpsMatch::get_left_display() const
{
    return left_player_;
}

std::string RpsMatch::get_right_display() const
{
    return right_player_;
}

void RpsMatch::play()
{
    auto left_strategy = RpsStrategyFactory::create(resolve_strategy_config(left_player_));
    auto right_strategy = RpsStrategyFactory::create(resolve_strategy_config(right_player_));

    int left_score = 0;
    int right_score = 0;
    std::optional<RpsMove> left_prev = std::nullopt;
    std::optional<RpsMove> right_prev = std::nullopt;

    for (std::size_t round = 0; round < Constants::RPS_ROUNDS; ++round)
    {
        RpsMove left_move = left_strategy->choose_move(round, right_prev);
        RpsMove right_move = right_strategy->choose_move(round, left_prev);

        int outcome = RpsStrategyFactory::compare_moves(left_move, right_move);
        if (outcome > 0)
        {
            ++left_score;
        }
        else if (outcome < 0)
        {
            ++right_score;
        }

        left_prev = left_move;
        right_prev = right_move;
    }

    bool left_wins = false;
    WinDecision decision = WinDecision::SCORE;

    if (left_score != right_score)
    {
        left_wins = left_score > right_score;
        decision = WinDecision::SCORE;
    }
    else
    {
        left_wins = left_entry_number_ < right_entry_number_;
        decision = WinDecision::ENTRY_NUMBER;
    }

    winner_player_ = left_wins ? left_player_ : right_player_;
    loser_player_ = left_wins ? right_player_ : left_player_;
    int winner_entry = left_wins ? left_entry_number_ : right_entry_number_;

    record_result(left_score, right_score, winner_player_, winner_entry, decision);
}

const std::string &RpsMatch::get_left_player() const
{
    return left_player_;
}

const std::string &RpsMatch::get_right_player() const
{
    return right_player_;
}

const std::string &RpsMatch::get_winner_player() const
{
    return winner_player_;
}

const std::string &RpsMatch::get_loser_player() const
{
    return loser_player_;
}

RpsStrategyConfig RpsMatch::resolve_strategy_config(const std::string &username) const
{
    auto it = strategies_.find(username);
    if (it != strategies_.end())
    {
        return it->second;
    }
    return RpsStrategyConfig{};
}