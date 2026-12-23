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

void UTournamentSystem::create_tournament(
    const std::string &name,
    bool has_football,
    bool has_rps)
{
    ensure_admin();

    if (!has_football && !has_rps)
    {
        throw BadRequestException();
    }

    if (tournament_names_.find(name) != tournament_names_.end())
    {
        throw BadRequestException();
    }

    int tournament_id = id_generator_.next();
    auto tournament = std::make_unique<Tournament>(tournament_id, name);

    if (has_football)
    {
        int cup_id = id_generator_.next();
        Cup *cup = tournament->add_football_cup(cup_id);
        cups_by_id_[cup_id] = cup;
    }

    if (has_rps)
    {
        int cup_id = id_generator_.next();
        Cup *cup = tournament->add_rps_cup(cup_id);
        cups_by_id_[cup_id] = cup;
    }

    tournament_names_.insert(name);
    tournaments_.emplace(tournament_id, std::move(tournament));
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

Tournament &UTournamentSystem::find_tournament(int tournament_id)
{
    auto it = tournaments_.find(tournament_id);
    if (it == tournaments_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Tournament &UTournamentSystem::find_tournament(int tournament_id) const
{
    auto it = tournaments_.find(tournament_id);
    if (it == tournaments_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

Cup &UTournamentSystem::find_cup(int cup_id)
{
    auto it = cups_by_id_.find(cup_id);
    if (it == cups_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}

const Cup &UTournamentSystem::find_cup(int cup_id) const
{
    auto it = cups_by_id_.find(cup_id);
    if (it == cups_by_id_.end())
    {
        throw NotFoundException();
    }
    return *(it->second);
}