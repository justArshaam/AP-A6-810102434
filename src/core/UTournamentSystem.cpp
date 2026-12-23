#include "core/UTournamentSystem.hpp"

#include <utility>

#include "exceptions/Exceptions.hpp"

UTournamentSystem::UTournamentSystem(std::unordered_map<std::string, User> users)
    : users_(std::move(users)),
      current_user_(nullptr),
      id_generator_() {}

bool UTournamentSystem::is_logged_in() const
{
    return current_user_ != nullptr;
}

const User *UTournamentSystem::get_current_user() const
{
    return current_user_;
}

void UTournamentSystem::login(const std::string &username, const std::string &password)
{
    ensure_logged_out();

    auto it = users_.find(username);
    if (it == users_.end())
    {
        throw NotFoundException();
    }

    if (!it->second.verify_password(password))
    {
        throw PermissionDeniedException();
    }

    current_user_ = &it->second;
}

void UTournamentSystem::logout()
{
    ensure_logged_in();
    current_user_ = nullptr;
}

void UTournamentSystem::ensure_logged_in() const
{
    if (current_user_ == nullptr)
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_logged_out() const
{
    if (current_user_ != nullptr)
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_admin() const
{
    ensure_logged_in();
    if (!current_user_->is_admin())
    {
        throw PermissionDeniedException();
    }
}

void UTournamentSystem::ensure_player() const
{
    ensure_logged_in();
    if (!current_user_->is_player())
    {
        throw PermissionDeniedException();
    }
}