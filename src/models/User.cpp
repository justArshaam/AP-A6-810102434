#include "models/User.hpp"

#include <utility>

#include "core/Constants.hpp"

User::User(std::string username, std::string password, UserRole role, PlayerSkills skills)
    : username_(std::move(username)),
      password_(std::move(password)),
      role_(role),
      skills_(skills) {}

const std::string &User::get_username() const
{
    return username_;
}

UserRole User::get_role() const
{
    return role_;
}

const PlayerSkills &User::get_skills() const
{
    return skills_;
}

bool User::is_admin() const
{
    return role_ == UserRole::ADMIN;
}

bool User::is_player() const
{
    return role_ == UserRole::PLAYER;
}

bool User::verify_password(const std::string &password) const
{
    return password_ == password;
}

int User::calculate_football_power() const
{
    return skills_.speed * Constants::WEIGHT_SPEED +
           skills_.strength * Constants::WEIGHT_STRENGTH +
           skills_.accuracy * Constants::WEIGHT_ACCURACY +
           skills_.stamina * Constants::WEIGHT_STAMINA +
           skills_.experience * Constants::WEIGHT_EXPERIENCE;
}