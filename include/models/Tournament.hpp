#ifndef TOURNAMENT_HPP
#define TOURNAMENT_HPP

#include <memory>
#include <string>
#include <vector>

#include "core/Types.hpp"
#include "models/Cup.hpp"
#include "models/FootballCup.hpp"
#include "models/RpsCup.hpp"

class Tournament
{
public:
    Tournament(int id, std::string name);

    int get_id() const;
    const std::string &get_name() const;
    TournamentState get_state() const;
    void set_state(TournamentState state);

    Cup *add_football_cup(int cup_id);
    Cup *add_rps_cup(int cup_id);

    bool has_football_cup() const;
    bool has_rps_cup() const;

    FootballCup *get_football_cup();
    const FootballCup *get_football_cup() const;
    RpsCup *get_rps_cup();
    const RpsCup *get_rps_cup() const;

    const std::vector<std::unique_ptr<Cup>> &get_cups() const;
    std::string format_cups() const;

private:
    int id_;
    std::string name_;
    TournamentState state_;
    std::vector<std::unique_ptr<Cup>> cups_;
    FootballCup *football_cup_;
    RpsCup *rps_cup_;
};

#endif