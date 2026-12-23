#ifndef USER_HPP
#define USER_HPP

#include <string>

#include "core/Types.hpp"

struct PlayerSkills
{
    int speed;
    int strength;
    int accuracy;
    int stamina;
    int experience;
};

class User
{
public:
    User(std::string username, std::string password, UserRole role, PlayerSkills skills);

    const std::string &get_username() const;
    UserRole get_role() const;
    const PlayerSkills &get_skills() const;

    bool is_admin() const;
    bool is_player() const;
    bool verify_password(const std::string &password) const;
    int calculate_football_power() const;

private:
    std::string username_;
    std::string password_;
    UserRole role_;
    PlayerSkills skills_;
};

#endif