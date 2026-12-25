#ifndef UTOURNAMENT_SYSTEM_HPP
#define UTOURNAMENT_SYSTEM_HPP

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "core/IdGenerator.hpp"
#include "core/Types.hpp"
#include "models/Cup.hpp"
#include "models/Invitation.hpp"
#include "models/Match.hpp"
#include "models/Team.hpp"
#include "models/Tournament.hpp"
#include "models/User.hpp"
#include "strategies/RpsStrategy.hpp"

struct InvitationInfo
{
    int invitation_id;
    int team_id;
    std::string team_name;
    std::string captain;
    InvitationState state;
};

class UTournamentSystem
{
public:
    explicit UTournamentSystem(std::unordered_map<std::string, User> users);

    bool is_logged_in() const;
    const User *get_current_user() const;

    void login(const std::string &username, const std::string &password);
    void logout();
    void create_tournament(const std::string &name, bool has_football, bool has_rps);
    void start_tournament(int tournament_id);
    void create_team(int tournament_id, const std::string &name);
    void invite(int team_id, const std::string &target_username);
    void accept_invitation(int invitation_id);
    void reject_invitation(int invitation_id);
    void register_in_cup(int cup_id, std::optional<int> team_id);
    void set_lineup(
        int match_id,
        const std::string &starter1,
        const std::string &starter2,
        const std::string &substitute);
    void set_strategy(int tournament_id, RpsStrategyConfig config);
    void start_match(int match_id);

    std::vector<const Tournament *> get_tournaments(bool mine_only) const;
    std::vector<const Cup *> get_cups(int tournament_id) const;
    std::vector<ParticipantInfo> get_participants(int cup_id) const;
    std::vector<const Team *> get_teams(int tournament_id) const;
    std::vector<InvitationInfo> get_invitations(int tournament_id) const;
    std::vector<const Match *> get_matches(int cup_id) const;
    const Match *get_match_result(int match_id) const;

private:
    void ensure_logged_in() const;
    void ensure_logged_out() const;
    void ensure_admin() const;
    void ensure_player() const;

    static bool is_player_participating_in_tournament(
        const Tournament &tournament,
        const std::string &username);

    void register_football_team(
        Tournament &tournament,
        FootballCup &cup,
        std::optional<int> team_id);
    void register_rps_player(Tournament &tournament, RpsCup &cup);

    const User &find_user(const std::string &username) const;
    Tournament &find_tournament(int tournament_id);
    const Tournament &find_tournament(int tournament_id) const;
    Cup &find_cup(int cup_id);
    const Cup &find_cup(int cup_id) const;
    Team &find_team(int team_id);
    const Team &find_team(int team_id) const;
    Invitation &find_invitation(int invitation_id);
    Match &find_match(int match_id);
    const Match &find_match(int match_id) const;

    std::unordered_map<std::string, User> users_;
    const User *current_user_;
    IdGenerator id_generator_;

    std::map<int, std::unique_ptr<Tournament>> tournaments_;
    std::unordered_set<std::string> tournament_names_;
    std::unordered_map<int, Cup *> cups_by_id_;
    std::unordered_map<int, Team *> teams_by_id_;
    std::unordered_map<int, Invitation *> invitations_by_id_;
    std::unordered_map<int, Match *> matches_by_id_;
};

#endif