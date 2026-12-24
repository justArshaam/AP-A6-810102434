#include "models/Cup.hpp"

#include <utility>

#include "core/Constants.hpp"

Cup::Cup(int id, int tournament_id)
    : id_(id),
      tournament_id_(tournament_id),
      state_(CupState::PENDING),
      champion_(std::nullopt),
      total_levels_(0) {}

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

bool Cup::is_terminal() const
{
    return state_ == CupState::FINISHED || state_ == CupState::SKIPPED;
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

std::vector<Match *> Cup::start(
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    std::size_t participant_count = get_participant_count();
    if (participant_count < Constants::MIN_CUP_PARTICIPANTS)
    {
        set_state(CupState::SKIPPED);
        return {};
    }

    std::size_t bracket_size = largest_power_of_two(participant_count);
    trim_participants(bracket_size);
    total_levels_ = compute_total_levels(bracket_size);
    set_state(CupState::RUNNING);

    return create_initial_matches(id_generator, users);
}

Match *Cup::handle_match_finished(
    const Match &finished_match,
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    on_match_completed(finished_match);

    int level = finished_match.get_level();
    if (level == total_levels_)
    {
        set_champion(extract_champion(finished_match));
        set_state(CupState::FINISHED);
        return nullptr;
    }

    int pos = finished_match.get_bracket_pos();
    int left_pos = (pos % 2 == 1) ? pos : (pos - 1);
    int right_pos = left_pos + 1;
    int sibling_pos = (pos == left_pos) ? right_pos : left_pos;

    Match *sibling = find_match_at(level, sibling_pos);
    if (sibling == nullptr || !sibling->is_finished())
    {
        return nullptr;
    }

    Match *left_match = find_match_at(level, left_pos);
    Match *right_match = find_match_at(level, right_pos);
    int next_pos = (left_pos + 1) / 2;

    return create_next_match(
        *left_match,
        *right_match,
        level + 1,
        next_pos,
        id_generator,
        users);
}

const std::vector<std::unique_ptr<Match>> &Cup::get_matches() const
{
    return matches_;
}

void Cup::on_match_completed(const Match &finished_match)
{
    (void)finished_match;
}

void Cup::set_state(CupState state)
{
    state_ = state;
}

void Cup::set_champion(std::string champion)
{
    champion_ = std::move(champion);
}

int Cup::get_total_levels() const
{
    return total_levels_;
}

Match *Cup::add_match(std::unique_ptr<Match> match)
{
    Match *ptr = match.get();
    bracket_grid_[{ptr->get_level(), ptr->get_bracket_pos()}] = ptr;
    matches_.push_back(std::move(match));
    return ptr;
}

Match *Cup::find_match_at(int level, int bracket_pos) const
{
    auto it = bracket_grid_.find({level, bracket_pos});
    if (it == bracket_grid_.end())
    {
        return nullptr;
    }
    return it->second;
}

std::size_t Cup::largest_power_of_two(std::size_t value)
{
    std::size_t power = 1;
    while (power * 2 <= value)
    {
        power *= 2;
    }
    return power;
}

int Cup::compute_total_levels(std::size_t bracket_size)
{
    int levels = 0;
    while (bracket_size > 1)
    {
        bracket_size /= 2;
        ++levels;
    }
    return levels;
}