#ifndef UTOURNAMENT_SYSTEM_HPP
#define UTOURNAMENT_SYSTEM_HPP

#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "core/IdGenerator.hpp"
#include "models/Cup.hpp"
#include "models/Tournament.hpp"
#include "models/User.hpp"

class UTournamentSystem
{
public:
    explicit UTournamentSystem(std::unordered_map<std::string, User> users);

    bool is_logged_in() const;
    const User *get_current_user() const;

    void login(const std::string &username, const std::string &password);
    void logout();
    void create_tournament(const std::string &name, bool has_football, bool has_rps);

private:
    void ensure_logged_in() const;
    void ensure_logged_out() const;
    void ensure_admin() const;
    void ensure_player() const;

    Tournament &find_tournament(int tournament_id);
    const Tournament &find_tournament(int tournament_id) const;
    Cup &find_cup(int cup_id);
    const Cup &find_cup(int cup_id) const;

    std::unordered_map<std::string, User> users_;
    const User *current_user_;
    IdGenerator id_generator_;

    std::map<int, std::unique_ptr<Tournament>> tournaments_;
    std::unordered_set<std::string> tournament_names_;
    std::unordered_map<int, Cup *> cups_by_id_;
};

#endif