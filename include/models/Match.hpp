#ifndef MATCH_HPP
#define MATCH_HPP

#include <optional>
#include <string>

#include "core/Types.hpp"

class Match
{
public:
    Match(int id, int cup_id, int tournament_id, int level, int bracket_pos);
    virtual ~Match() = default;

    int get_id() const;
    int get_cup_id() const;
    int get_tournament_id() const;
    int get_level() const;
    int get_bracket_pos() const;
    MatchState get_state() const;

    bool is_pending() const;
    bool is_finished() const;

    int get_left_score() const;
    int get_right_score() const;
    const std::string &get_winner_display() const;
    int get_winner_entry_number() const;
    std::optional<WinDecision> get_decision() const;

    virtual GameType get_game_type() const = 0;
    virtual std::string get_left_display() const = 0;
    virtual std::string get_right_display() const = 0;
    virtual void play() = 0;

protected:
    void record_result(
        int left_score,
        int right_score,
        std::string winner_display,
        int winner_entry_number,
        WinDecision decision);

private:
    int id_;
    int cup_id_;
    int tournament_id_;
    int level_;
    int bracket_pos_;
    MatchState state_;

    int left_score_;
    int right_score_;
    std::string winner_display_;
    int winner_entry_number_;
    std::optional<WinDecision> decision_;
};

#endif