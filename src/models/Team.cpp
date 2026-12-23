#include "models/Team.hpp"

#include <utility>

#include "core/Constants.hpp"

Team::Team(int id, int tournament_id, std::string name, std::string captain_username)
    : id_(id),
      tournament_id_(tournament_id),
      name_(std::move(name)),
      captain_username_(std::move(captain_username)),
      registered_(false)
{
    members_.insert(captain_username_);
}

int Team::get_id() const
{
    return id_;
}

int Team::get_tournament_id() const
{
    return tournament_id_;
}

const std::string &Team::get_name() const
{
    return name_;
}

const std::string &Team::get_captain() const
{
    return captain_username_;
}

const std::set<std::string> &Team::get_members() const
{
    return members_;
}

std::size_t Team::member_count() const
{
    return members_.size();
}

bool Team::is_full() const
{
    return members_.size() >= Constants::TEAM_CAPACITY;
}

bool Team::is_captain(const std::string &username) const
{
    return captain_username_ == username;
}

bool Team::has_member(const std::string &username) const
{
    return members_.find(username) != members_.end();
}

bool Team::is_registered() const
{
    return registered_;
}

void Team::set_registered(bool registered)
{
    registered_ = registered;
}

void Team::add_member(const std::string &username)
{
    members_.insert(username);
}

std::string Team::format_members() const
{
    std::string result;
    bool first = true;
    for (const std::string &member : members_)
    {
        if (!first)
        {
            result += Constants::CSV_DELIMITER;
        }
        result += member;
        first = false;
    }
    return result;
}