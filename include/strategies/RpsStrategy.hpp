#ifndef RPS_STRATEGY_HPP
#define RPS_STRATEGY_HPP

#include <cstddef>
#include <memory>
#include <optional>
#include <string>

#include "core/Types.hpp"

struct RpsStrategyConfig
{
    RpsStrategyType type = RpsStrategyType::ROCK_N_ROLL;
    std::string custom_moves;
};

class RpsStrategy
{
public:
    virtual ~RpsStrategy() = default;

    virtual RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const = 0;
};

class RockNRollStrategy : public RpsStrategy
{
public:
    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;
};

class AlwaysRockStrategy : public RpsStrategy
{
public:
    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;
};

class AlwaysPaperStrategy : public RpsStrategy
{
public:
    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;
};

class AlwaysScissorsStrategy : public RpsStrategy
{
public:
    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;
};

class CounterStrategy : public RpsStrategy
{
public:
    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;
};

class CustomStrategy : public RpsStrategy
{
public:
    explicit CustomStrategy(std::string moves);

    RpsMove choose_move(
        std::size_t round_index,
        std::optional<RpsMove> opponent_prev_move) const override;

private:
    std::string moves_;
};

class RpsStrategyFactory
{
public:
    static std::unique_ptr<RpsStrategy> create(const RpsStrategyConfig &config);
    static std::optional<RpsStrategyType> parse_type(const std::string &raw);
    static bool is_valid_custom_moves(const std::string &moves);
    static RpsMove char_to_move(char ch);
    static RpsMove counter_move(RpsMove move);
    static int compare_moves(RpsMove left, RpsMove right);
};

#endif