#ifndef CUP_HPP
#define CUP_HPP

#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "core/IdGenerator.hpp"
#include "core/Types.hpp"
#include "models/Match.hpp"
#include "models/User.hpp"

struct ParticipantInfo
{
    int entry_number;
    std::string name;
};

class Cup
{
public:
    Cup(int id, int tournament_id);
    virtual ~Cup() = default;

    int get_id() const;
    int get_tournament_id() const;
    CupState get_state() const;
    bool is_terminal() const;
    const std::optional<std::string> &get_champion() const;
    std::string get_champion_display() const;

    std::vector<Match *> start(
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users);

    Match *handle_match_finished(
        const Match &finished_match,
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users);

    const std::vector<std::unique_ptr<Match>> &get_matches() const;

    virtual GameType get_game_type() const = 0;
    virtual std::size_t get_participant_count() const = 0;
    virtual bool has_player_registered(const std::string &username) const = 0;
    virtual std::vector<ParticipantInfo> get_participants_info() const = 0;

protected:
    virtual void trim_participants(std::size_t target_size) = 0;
    virtual std::vector<Match *> create_initial_matches(
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) = 0;
    virtual void on_match_completed(const Match &finished_match);
    virtual std::string extract_champion(const Match &final_match) const = 0;
    virtual Match *create_next_match(
        const Match &left_match,
        const Match &right_match,
        int next_level,
        int next_bracket_pos,
        IdGenerator &id_generator,
        const std::unordered_map<std::string, User> &users) = 0;

    void set_state(CupState state);
    void set_champion(std::string champion);
    int get_total_levels() const;
    Match *add_match(std::unique_ptr<Match> match);
    Match *find_match_at(int level, int bracket_pos) const;

    static std::size_t largest_power_of_two(std::size_t value);
    static int compute_total_levels(std::size_t bracket_size);

private:
    int id_;
    int tournament_id_;
    CupState state_;
    std::optional<std::string> champion_;
    int total_levels_;
    std::vector<std::unique_ptr<Match>> matches_;
    std::map<std::pair<int, int>, Match *> bracket_grid_;
};

#endif