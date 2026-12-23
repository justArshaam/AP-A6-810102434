#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>

#include "core/Constants.hpp"

enum class UserRole
{
    ADMIN,
    PLAYER
};

enum class TournamentState
{
    REGISTRATION,
    RUNNING,
    FINISHED
};

enum class CupState
{
    PENDING,
    RUNNING,
    FINISHED,
    SKIPPED
};

enum class MatchState
{
    PENDING,
    FINISHED
};

enum class InvitationState
{
    PENDING,
    ACCEPTED,
    REJECTED
};

enum class GameType
{
    FOOTBALL,
    RPS
};

enum class WinDecision
{
    SCORE,
    CAPTAIN,
    ENTRY_NUMBER
};

enum class RpsStrategyType
{
    ROCK_N_ROLL,
    ALWAYS_ROCK,
    ALWAYS_PAPER,
    ALWAYS_SCISSORS,
    COUNTER,
    CUSTOM
};

enum class RpsMove
{
    ROCK,
    PAPER,
    SCISSORS
};

inline std::string to_string(TournamentState state)
{
    switch (state)
    {
    case TournamentState::REGISTRATION:
        return "REGISTRATION";
    case TournamentState::RUNNING:
        return "RUNNING";
    case TournamentState::FINISHED:
        return "FINISHED";
    }
    return "";
}

inline std::string to_string(CupState state)
{
    switch (state)
    {
    case CupState::PENDING:
        return "PENDING";
    case CupState::RUNNING:
        return "RUNNING";
    case CupState::FINISHED:
        return "FINISHED";
    case CupState::SKIPPED:
        return "SKIPPED";
    }
    return "";
}

inline std::string to_string(MatchState state)
{
    switch (state)
    {
    case MatchState::PENDING:
        return "PENDING";
    case MatchState::FINISHED:
        return "FINISHED";
    }
    return "";
}

inline std::string to_string(InvitationState state)
{
    switch (state)
    {
    case InvitationState::PENDING:
        return "PENDING";
    case InvitationState::ACCEPTED:
        return "ACCEPTED";
    case InvitationState::REJECTED:
        return "REJECTED";
    }
    return "";
}

inline std::string to_string(GameType type)
{
    switch (type)
    {
    case GameType::FOOTBALL:
        return Constants::GAME_FOOTBALL;
    case GameType::RPS:
        return Constants::GAME_RPS;
    }
    return "";
}

inline std::string to_string(WinDecision decision)
{
    switch (decision)
    {
    case WinDecision::SCORE:
        return "SCORE";
    case WinDecision::CAPTAIN:
        return "CAPTAIN";
    case WinDecision::ENTRY_NUMBER:
        return "ENTRY_NUMBER";
    }
    return "";
}

#endif