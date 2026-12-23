#include "models/FootballMatch.hpp"

#include <utility>

#include "core/Constants.hpp"

FootballMatch::FootballMatch(
    int id,
    int cup_id,
    int tournament_id,
    int level,
    int bracket_pos,
    Team *left_team,
    int left_entry_number,
    Team *right_team,
    int right_entry_number,
    const std::unordered_map<std::string, User> &users)
    : Match(id, cup_id, tournament_id, level, bracket_pos),
      left_team_(left_team),
      left_entry_number_(left_entry_number),
      right_team_(right_team),
      right_entry_number_(right_entry_number),
      users_(users),
      left_lineup_(std::nullopt),
      right_lineup_(std::nullopt),
      winner_team_(nullptr) {}

GameType FootballMatch::get_game_type() const
{
    return GameType::FOOTBALL;
}

std::string FootballMatch::get_left_display() const
{
    return std::to_string(left_team_->get_id());
}

std::string FootballMatch::get_right_display() const
{
    return std::to_string(right_team_->get_id());
}

void FootballMatch::play()
{
    int left_score = compute_team_score(*left_team_, left_lineup_);
    int right_score = compute_team_score(*right_team_, right_lineup_);

    bool left_wins = false;
    WinDecision decision = WinDecision::SCORE;

    if (left_score != right_score)
    {
        left_wins = left_score > right_score;
        decision = WinDecision::SCORE;
    }
    else
    {
        int left_cap_power = users_.at(left_team_->get_captain()).calculate_football_power();
        int right_cap_power = users_.at(right_team_->get_captain()).calculate_football_power();
        if (left_cap_power != right_cap_power)
        {
            left_wins = left_cap_power > right_cap_power;
            decision = WinDecision::CAPTAIN;
        }
        else
        {
            left_wins = left_entry_number_ < right_entry_number_;
            decision = WinDecision::ENTRY_NUMBER;
        }
    }

    winner_team_ = left_wins ? left_team_ : right_team_;
    int winner_entry = left_wins ? left_entry_number_ : right_entry_number_;
    record_result(
        left_score,
        right_score,
        std::to_string(winner_team_->get_id()),
        winner_entry,
        decision);
}

Team *FootballMatch::get_left_team() const
{
    return left_team_;
}

Team *FootballMatch::get_right_team() const
{
    return right_team_;
}

Team *FootballMatch::get_winner_team() const
{
    return winner_team_;
}

Team *FootballMatch::find_team_by_captain(const std::string &captain_username) const
{
    if (left_team_->is_captain(captain_username))
    {
        return left_team_;
    }
    if (right_team_->is_captain(captain_username))
    {
        return right_team_;
    }
    return nullptr;
}

void FootballMatch::set_lineup(int team_id, FootballLineup lineup)
{
    if (left_team_->get_id() == team_id)
    {
        left_lineup_ = std::move(lineup);
    }
    else if (right_team_->get_id() == team_id)
    {
        right_lineup_ = std::move(lineup);
    }
}

FootballLineup FootballMatch::make_default_lineup(const Team &team)
{
    const auto &members = team.get_members();
    auto it = members.begin();
    std::string starter1 = *it++;
    std::string starter2 = *it++;
    std::string substitute = *it;
    return FootballLineup{
        std::move(starter1),
        std::move(starter2),
        std::move(substitute)};
}

int FootballMatch::compute_team_score(
    const Team &team,
    const std::optional<FootballLineup> &custom_lineup) const
{
    FootballLineup lineup = custom_lineup.has_value()
                                ? *custom_lineup
                                : make_default_lineup(team);

    int starter1_power = users_.at(lineup.starter1).calculate_football_power();
    int starter2_power = users_.at(lineup.starter2).calculate_football_power();
    int substitute_power = users_.at(lineup.substitute).calculate_football_power();

    return Constants::STARTER_MULTIPLIER * (starter1_power + starter2_power) +
           Constants::SUBSTITUTE_MULTIPLIER * substitute_power;
}