#ifndef INVITATION_HPP
#define INVITATION_HPP

#include <string>

#include "core/Types.hpp"

class Invitation
{
public:
    Invitation(int id, int tournament_id, int team_id, std::string receiver_username);

    int get_id() const;
    int get_tournament_id() const;
    int get_team_id() const;
    const std::string &get_receiver() const;
    InvitationState get_state() const;

    bool is_pending() const;
    void accept();
    void reject();

private:
    int id_;
    int tournament_id_;
    int team_id_;
    std::string receiver_username_;
    InvitationState state_;
};

#endif