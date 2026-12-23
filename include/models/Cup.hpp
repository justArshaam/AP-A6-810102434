#ifndef CUP_HPP
#define CUP_HPP

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "core/Types.hpp"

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
    const std::optional<std::string> &get_champion() const;
    std::string get_champion_display() const;

    virtual GameType get_game_type() const = 0;
    virtual std::size_t get_participant_count() const = 0;
    virtual bool has_player_registered(const std::string &username) const = 0;
    virtual std::vector<ParticipantInfo> get_participants_info() const = 0;

protected:
    void set_state(CupState state);
    void set_champion(std::string champion);

private:
    int id_;
    int tournament_id_;
    CupState state_;
    std::optional<std::string> champion_;
};

#endif