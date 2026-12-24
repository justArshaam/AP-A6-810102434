#include "models/RpsCup.hpp"

#include <memory>
#include <utility>

#include "core/Constants.hpp"
#include "models/RpsMatch.hpp"

RpsCup::RpsCup(int id, int tournament_id)
    : Cup(id, tournament_id) {}

GameType RpsCup::get_game_type() const
{
    return GameType::RPS;
}

std::size_t RpsCup::get_participant_count() const
{
    return registered_players_.size();
}

bool RpsCup::has_player_registered(const std::string &username) const
{
    return registered_player_set_.find(username) != registered_player_set_.end();
}

std::vector<ParticipantInfo> RpsCup::get_participants_info() const
{
    std::vector<ParticipantInfo> result;
    result.reserve(registered_players_.size());
    for (std::size_t i = 0; i < registered_players_.size(); ++i)
    {
        result.push_back({static_cast<int>(i + 1), registered_players_[i]});
    }
    return result;
}

void RpsCup::register_player(const std::string &username)
{
    registered_players_.push_back(username);
    registered_player_set_.insert(username);
}

const std::vector<std::string> &RpsCup::get_registered_players() const
{
    return registered_players_;
}

void RpsCup::set_strategy(const std::string &username, RpsStrategyConfig config)
{
    strategies_[username] = std::move(config);
}

bool RpsCup::is_player_eliminated(const std::string &username) const
{
    return eliminated_players_.find(username) != eliminated_players_.end();
}

void RpsCup::mark_player_eliminated(const std::string &username)
{
    eliminated_players_.insert(username);
}

void RpsCup::trim_participants(std::size_t target_size)
{
    while (registered_players_.size() > target_size)
    {
        std::string removed = registered_players_.back();
        registered_players_.pop_back();
        registered_player_set_.erase(removed);
        strategies_.erase(removed);
    }
}

std::vector<Match *> RpsCup::create_initial_matches(
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    (void)users;
    std::vector<Match *> created;
    std::size_t match_count = registered_players_.size() / 2;
    created.reserve(match_count);

    for (std::size_t i = 0; i < match_count; ++i)
    {
        const std::string &left_player = registered_players_[2 * i];
        const std::string &right_player = registered_players_[2 * i + 1];
        int left_entry = static_cast<int>(2 * i + 1);
        int right_entry = static_cast<int>(2 * i + 2);
        int match_id = id_generator.next();

        auto match = std::make_unique<RpsMatch>(
            match_id,
            get_id(),
            get_tournament_id(),
            Constants::INITIAL_LEVEL,
            static_cast<int>(i + 1),
            left_player,
            left_entry,
            right_player,
            right_entry,
            strategies_);
        created.push_back(add_match(std::move(match)));
    }

    return created;
}

void RpsCup::on_match_completed(const Match &finished_match)
{
    const auto &rps_match = static_cast<const RpsMatch &>(finished_match);
    mark_player_eliminated(rps_match.get_loser_player());
}

std::string RpsCup::extract_champion(const Match &final_match) const
{
    const auto &rps_match = static_cast<const RpsMatch &>(final_match);
    return rps_match.get_winner_player();
}

Match *RpsCup::create_next_match(
    const Match &left_match,
    const Match &right_match,
    int next_level,
    int next_bracket_pos,
    IdGenerator &id_generator,
    const std::unordered_map<std::string, User> &users)
{
    (void)users;
    const auto &left_rps = static_cast<const RpsMatch &>(left_match);
    const auto &right_rps = static_cast<const RpsMatch &>(right_match);
    int match_id = id_generator.next();

    auto match = std::make_unique<RpsMatch>(
        match_id,
        get_id(),
        get_tournament_id(),
        next_level,
        next_bracket_pos,
        left_rps.get_winner_player(),
        left_rps.get_winner_entry_number(),
        right_rps.get_winner_player(),
        right_rps.get_winner_entry_number(),
        strategies_);
    return add_match(std::move(match));
}