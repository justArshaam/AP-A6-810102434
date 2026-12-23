#include "models/Invitation.hpp"

#include <utility>

Invitation::Invitation(int id, int tournament_id, int team_id, std::string receiver_username)
    : id_(id),
      tournament_id_(tournament_id),
      team_id_(team_id),
      receiver_username_(std::move(receiver_username)),
      state_(InvitationState::PENDING) {}

int Invitation::get_id() const
{
    return id_;
}

int Invitation::get_tournament_id() const
{
    return tournament_id_;
}

int Invitation::get_team_id() const
{
    return team_id_;
}

const std::string &Invitation::get_receiver() const
{
    return receiver_username_;
}

InvitationState Invitation::get_state() const
{
    return state_;
}

bool Invitation::is_pending() const
{
    return state_ == InvitationState::PENDING;
}

void Invitation::accept()
{
    state_ = InvitationState::ACCEPTED;
}

void Invitation::reject()
{
    state_ = InvitationState::REJECTED;
}