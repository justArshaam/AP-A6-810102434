#include "strategies/RpsStrategy.hpp"

#include <utility>

#include "core/Constants.hpp"

RpsMove RockNRollStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)opponent_prev_move;
    switch (round_index % 3)
    {
    case 0:
        return RpsMove::ROCK;
    case 1:
        return RpsMove::PAPER;
    default:
        return RpsMove::SCISSORS;
    }
}

RpsMove AlwaysRockStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)round_index;
    (void)opponent_prev_move;
    return RpsMove::ROCK;
}

RpsMove AlwaysPaperStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)round_index;
    (void)opponent_prev_move;
    return RpsMove::PAPER;
}

RpsMove AlwaysScissorsStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)round_index;
    (void)opponent_prev_move;
    return RpsMove::SCISSORS;
}

RpsMove CounterStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)round_index;
    if (!opponent_prev_move.has_value())
    {
        return RpsMove::ROCK;
    }
    return RpsStrategyFactory::counter_move(*opponent_prev_move);
}

CustomStrategy::CustomStrategy(std::string moves)
    : moves_(std::move(moves)) {}

RpsMove CustomStrategy::choose_move(
    std::size_t round_index,
    std::optional<RpsMove> opponent_prev_move) const
{
    (void)opponent_prev_move;
    return RpsStrategyFactory::char_to_move(moves_[round_index]);
}

std::unique_ptr<RpsStrategy> RpsStrategyFactory::create(const RpsStrategyConfig &config)
{
    switch (config.type)
    {
    case RpsStrategyType::ROCK_N_ROLL:
        return std::make_unique<RockNRollStrategy>();
    case RpsStrategyType::ALWAYS_ROCK:
        return std::make_unique<AlwaysRockStrategy>();
    case RpsStrategyType::ALWAYS_PAPER:
        return std::make_unique<AlwaysPaperStrategy>();
    case RpsStrategyType::ALWAYS_SCISSORS:
        return std::make_unique<AlwaysScissorsStrategy>();
    case RpsStrategyType::COUNTER:
        return std::make_unique<CounterStrategy>();
    case RpsStrategyType::CUSTOM:
        return std::make_unique<CustomStrategy>(config.custom_moves);
    }
    return std::make_unique<RockNRollStrategy>();
}

std::optional<RpsStrategyType> RpsStrategyFactory::parse_type(const std::string &raw)
{
    if (raw == Constants::STRATEGY_ROCK_N_ROLL)
        return RpsStrategyType::ROCK_N_ROLL;
    if (raw == Constants::STRATEGY_ALWAYS_ROCK)
        return RpsStrategyType::ALWAYS_ROCK;
    if (raw == Constants::STRATEGY_ALWAYS_PAPER)
        return RpsStrategyType::ALWAYS_PAPER;
    if (raw == Constants::STRATEGY_ALWAYS_SCISSORS)
        return RpsStrategyType::ALWAYS_SCISSORS;
    if (raw == Constants::STRATEGY_COUNTER)
        return RpsStrategyType::COUNTER;
    if (raw == Constants::STRATEGY_CUSTOM)
        return RpsStrategyType::CUSTOM;
    return std::nullopt;
}

bool RpsStrategyFactory::is_valid_custom_moves(const std::string &moves)
{
    if (moves.size() != Constants::CUSTOM_MOVES_LENGTH)
    {
        return false;
    }
    for (char ch : moves)
    {
        if (ch != Constants::MOVE_CHAR_ROCK &&
            ch != Constants::MOVE_CHAR_PAPER &&
            ch != Constants::MOVE_CHAR_SCISSORS)
        {
            return false;
        }
    }
    return true;
}

RpsMove RpsStrategyFactory::char_to_move(char ch)
{
    if (ch == Constants::MOVE_CHAR_ROCK)
        return RpsMove::ROCK;
    if (ch == Constants::MOVE_CHAR_PAPER)
        return RpsMove::PAPER;
    return RpsMove::SCISSORS;
}

RpsMove RpsStrategyFactory::counter_move(RpsMove move)
{
    switch (move)
    {
    case RpsMove::ROCK:
        return RpsMove::PAPER;
    case RpsMove::PAPER:
        return RpsMove::SCISSORS;
    case RpsMove::SCISSORS:
        return RpsMove::ROCK;
    }
    return RpsMove::ROCK;
}

int RpsStrategyFactory::compare_moves(RpsMove left, RpsMove right)
{
    if (left == right)
    {
        return 0;
    }
    if ((left == RpsMove::ROCK && right == RpsMove::SCISSORS) ||
        (left == RpsMove::SCISSORS && right == RpsMove::PAPER) ||
        (left == RpsMove::PAPER && right == RpsMove::ROCK))
    {
        return 1;
    }
    return -1;
}