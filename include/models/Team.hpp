#ifndef TEAM_HPP
#define TEAM_HPP

#include <cstddef>
#include <set>
#include <string>

class Team
{
public:
    Team(int id, int tournament_id, std::string name, std::string captain_username);

    int get_id() const;
    int get_tournament_id() const;
    const std::string &get_name() const;
    const std::string &get_captain() const;
    const std::set<std::string> &get_members() const;

    std::size_t member_count() const;
    bool is_full() const;
    bool is_captain(const std::string &username) const;
    bool has_member(const std::string &username) const;

    bool is_registered() const;
    void set_registered(bool registered);

    void add_member(const std::string &username);
    std::string format_members() const;

private:
    int id_;
    int tournament_id_;
    std::string name_;
    std::string captain_username_;
    std::set<std::string> members_;
    bool registered_;
};

#endif