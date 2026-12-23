#include "models/Match.hpp"

#include <utility>

Match::Match(int id, int cup_id, int tournament_id, int level, int bracket_pos)
    : id_(id),
      cup_id_(cup_id),
      tournament_id_(tournament_id),
      level_(level),
      bracket_pos_(bracket_pos),
      state_(MatchState::PENDING),
      left_score_(0),
      right_score_(0),
      winner_entry_number_(0),
      decision_(std::nullopt) {}

int Match::get_id() const
{
    return id_;
}

int Match::get_cup_id() const
{
    return cup_id_;
}

int Match::get_tournament_id() const
{
    return tournament_id_;
}

int Match::get_level() const
{
    return level_;
}

int Match::get_bracket_pos() const
{
    return bracket_pos_;
}

MatchState Match::get_state() const
{
    return state_;
}

bool Match::is_pending() const
{
    return state_ == MatchState::PENDING;
}

bool Match::is_finished() const
{
    return state_ == MatchState::FINISHED;
}

int Match::get_left_score() const
{
    return left_score_;
}

int Match::get_right_score() const
{
    return right_score_;
}

const std::string &Match::get_winner_display() const
{
    return winner_display_;
}

int Match::get_winner_entry_number() const
{
    return winner_entry_number_;
}

std::optional<WinDecision> Match::get_decision() const
{
    return decision_;
}

void Match::record_result(
    int left_score,
    int right_score,
    std::string winner_display,
    int winner_entry_number,
    WinDecision decision)
{
    left_score_ = left_score;
    right_score_ = right_score;
    winner_display_ = std::move(winner_display);
    winner_entry_number_ = winner_entry_number;
    decision_ = decision;
    state_ = MatchState::FINISHED;
}