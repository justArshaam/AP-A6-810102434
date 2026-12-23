#ifndef UTOURNAMENT_SYSTEM_HPP
#define UTOURNAMENT_SYSTEM_HPP

#include <string>
#include <unordered_map>

#include "core/IdGenerator.hpp"
#include "models/User.hpp"

class UTournamentSystem
{
public:
    explicit UTournamentSystem(std::unordered_map<std::string, User> users);

    bool is_logged_in() const;
    const User *get_current_user() const;

    void login(const std::string &username, const std::string &password);
    void logout();

private:
    void ensure_logged_in() const;
    void ensure_logged_out() const;
    void ensure_admin() const;
    void ensure_player() const;

    std::unordered_map<std::string, User> users_;
    const User *current_user_;
    IdGenerator id_generator_;
};

#endif