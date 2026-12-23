#ifndef TOURNAMENT_HPP
#define TOURNAMENT_HPP

#include <map>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "core/Types.hpp"
#include "models/Cup.hpp"
#include "models/FootballCup.hpp"
#include "models/Invitation.hpp"
#include "models/RpsCup.hpp"
#include "models/Team.hpp"

class Tournament
{
public:
    Tournament(int id, std::string name);

    int get_id() const;
    const std::string &get_name() const;
    TournamentState get_state() const;
    void set_state(TournamentState state);
    void update_finished_state();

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

    bool has_team_name(const std::string &name) const;
    bool has_player_in_any_team(const std::string &username) const;
    Team *add_team(int team_id, const std::string &name, const std::string &captain_username);
    Team *find_team(int team_id);
    const Team *find_team(int team_id) const;
    const std::map<int, std::unique_ptr<Team>> &get_teams() const;

    bool has_pending_invitation(int team_id, const std::string &username) const;
    Invitation *add_invitation(int invitation_id, int team_id, const std::string &receiver_username);
    const std::map<int, std::unique_ptr<Invitation>> &get_invitations() const;

    void reject_other_pending_invitations_for_player(
        const std::string &username,
        int excluded_invitation_id);
    void reject_pending_invitations_for_team(int team_id);
    void reject_all_pending_invitations();

private:
    int id_;
    std::string name_;
    TournamentState state_;
    std::vector<std::unique_ptr<Cup>> cups_;
    FootballCup *football_cup_;
    RpsCup *rps_cup_;

    std::map<int, std::unique_ptr<Team>> teams_;
    std::unordered_set<std::string> team_names_;
    std::map<int, std::unique_ptr<Invitation>> invitations_;
};

#endif