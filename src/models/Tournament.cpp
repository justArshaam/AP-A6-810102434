#include "models/Tournament.hpp"

#include <utility>

#include "core/Constants.hpp"

Tournament::Tournament(int id, std::string name)
    : id_(id),
      name_(std::move(name)),
      state_(TournamentState::REGISTRATION),
      football_cup_(nullptr),
      rps_cup_(nullptr) {}

int Tournament::get_id() const
{
    return id_;
}

const std::string &Tournament::get_name() const
{
    return name_;
}

TournamentState Tournament::get_state() const
{
    return state_;
}

void Tournament::set_state(TournamentState state)
{
    state_ = state;
}

Cup *Tournament::add_football_cup(int cup_id)
{
    auto cup = std::make_unique<FootballCup>(cup_id, id_);
    football_cup_ = cup.get();
    cups_.push_back(std::move(cup));
    return football_cup_;
}

Cup *Tournament::add_rps_cup(int cup_id)
{
    auto cup = std::make_unique<RpsCup>(cup_id, id_);
    rps_cup_ = cup.get();
    cups_.push_back(std::move(cup));
    return rps_cup_;
}

bool Tournament::has_football_cup() const
{
    return football_cup_ != nullptr;
}

bool Tournament::has_rps_cup() const
{
    return rps_cup_ != nullptr;
}

FootballCup *Tournament::get_football_cup()
{
    return football_cup_;
}

const FootballCup *Tournament::get_football_cup() const
{
    return football_cup_;
}

RpsCup *Tournament::get_rps_cup()
{
    return rps_cup_;
}

const RpsCup *Tournament::get_rps_cup() const
{
    return rps_cup_;
}

const std::vector<std::unique_ptr<Cup>> &Tournament::get_cups() const
{
    return cups_;
}

std::string Tournament::format_cups() const
{
    std::string result;
    for (std::size_t i = 0; i < cups_.size(); ++i)
    {
        if (i > 0)
        {
            result += Constants::CSV_DELIMITER;
        }
        result += to_string(cups_[i]->get_game_type());
    }
    return result;
}