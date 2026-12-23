#include "models/Cup.hpp"

#include <utility>

#include "core/Constants.hpp"

Cup::Cup(int id, int tournament_id)
    : id_(id),
      tournament_id_(tournament_id),
      state_(CupState::PENDING),
      champion_(std::nullopt) {}

int Cup::get_id() const
{
    return id_;
}

int Cup::get_tournament_id() const
{
    return tournament_id_;
}

CupState Cup::get_state() const
{
    return state_;
}

const std::optional<std::string> &Cup::get_champion() const
{
    return champion_;
}

std::string Cup::get_champion_display() const
{
    if (champion_.has_value())
    {
        return *champion_;
    }
    return Constants::EMPTY_FIELD;
}

void Cup::set_state(CupState state)
{
    state_ = state;
}

void Cup::set_champion(std::string champion)
{
    champion_ = std::move(champion);
}