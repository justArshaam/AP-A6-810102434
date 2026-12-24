#ifndef FOOTBALL_CUP_HPP
#define FOOTBALL_CUP_HPP

#include <string>
#include <unordered_set>
#include <vector>

#include "models/Cup.hpp"
#include "models/Team.hpp"

class FootballCup : public Cup
{
public:
    FootballCup(int id, int tournament_id);

    GameType get_game_type() const override;
    std::size_t get_participant_count() const override;
    bool has_player_registered(const std::string &username) const override;
    std::vector<ParticipantInfo> get_participants_info() const override;

    bool has_team(int team_id) const;
    bool has_any_member_registered(const Team &team) const;
    void register_team(Team *team);
    const std::vector<Team *> &get_registered_teams() const;

protected:
    void trim_participants(std::size_t target_size) override;
    std::vector<Match *> create_initial_matches(
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) override;
    std::string extract_champion(const Match &final_match) const override;
    Match *create_next_match(
        const Match &left_match,
        const Match &right_match,
        int next_level,
        int next_bracket_pos,
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) override;

private:
    std::vector<Team *> registered_teams_;
    std::unordered_set<int> registered_team_ids_;
    std::unordered_set<std::string> registered_players_;
};

#endif