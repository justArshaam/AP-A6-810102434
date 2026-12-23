#ifndef FOOTBALL_MATCH_HPP
#define FOOTBALL_MATCH_HPP

#include <optional>
#include <string>
#include <unordered_map>

#include "models/Match.hpp"
#include "models/Team.hpp"
#include "models/User.hpp"

struct FootballLineup
{
    std::string starter1;
    std::string starter2;
    std::string substitute;
};

class FootballMatch : public Match
{
public:
    FootballMatch(
        int id,
        int cup_id,
        int tournament_id,
        int level,
        int bracket_pos,
        Team *left_team,
        int left_entry_number,
        Team *right_team,
        int right_entry_number,
        const std::unordered_map<std::string, User> &users);

    GameType get_game_type() const override;
    std::string get_left_display() const override;
    std::string get_right_display() const override;
    void play() override;

    Team *get_left_team() const;
    Team *get_right_team() const;
    Team *get_winner_team() const;
    Team *find_team_by_captain(const std::string &captain_username) const;

    void set_lineup(int team_id, FootballLineup lineup);

private:
    static FootballLineup make_default_lineup(const Team &team);
    int compute_team_score(
        const Team &team,
        const std::optional<FootballLineup> &custom_lineup) const;

    Team *left_team_;
    int left_entry_number_;
    Team *right_team_;
    int right_entry_number_;
    const std::unordered_map<std::string, User> &users_;

    std::optional<FootballLineup> left_lineup_;
    std::optional<FootballLineup> right_lineup_;
    Team *winner_team_;
};

#endif