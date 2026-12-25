#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <cstddef>

namespace Constants
{

    inline constexpr int INITIAL_ID = 1;
    inline constexpr int INITIAL_LEVEL = 1;
    inline constexpr std::size_t TEAM_CAPACITY = 3;
    inline constexpr std::size_t STARTERS_COUNT = 2;
    inline constexpr std::size_t MIN_CUP_PARTICIPANTS = 2;
    inline constexpr std::size_t RPS_ROUNDS = 5;
    inline constexpr std::size_t CUSTOM_MOVES_LENGTH = 5;

    inline constexpr int WEIGHT_SPEED = 25;
    inline constexpr int WEIGHT_STRENGTH = 15;
    inline constexpr int WEIGHT_ACCURACY = 30;
    inline constexpr int WEIGHT_STAMINA = 20;
    inline constexpr int WEIGHT_EXPERIENCE = 10;

    inline constexpr int STARTER_MULTIPLIER = 2;
    inline constexpr int SUBSTITUTE_MULTIPLIER = 1;

    inline constexpr std::size_t CSV_EXPECTED_COLUMNS = 8;
    inline constexpr char CSV_DELIMITER = ',';

    inline constexpr const char *RESP_OK = "OK";
    inline constexpr const char *RESP_EMPTY = "Empty";
    inline constexpr const char *RESP_NOT_FOUND = "Not Found";
    inline constexpr const char *RESP_BAD_REQUEST = "Bad Request";
    inline constexpr const char *RESP_PERMISSION_DENIED = "Permission Denied";

    inline constexpr const char *ROLE_ADMIN = "admin";
    inline constexpr const char *ROLE_PLAYER = "player";

    inline constexpr const char *GAME_FOOTBALL = "football";
    inline constexpr const char *GAME_RPS = "rps";

    inline constexpr const char *FLAG_YES = "yes";
    inline constexpr const char *FLAG_NO = "no";
    inline constexpr const char *EMPTY_FIELD = "-";

    inline constexpr const char *METHOD_GET = "GET";
    inline constexpr const char *METHOD_POST = "POST";
    inline constexpr const char *METHOD_PUT = "PUT";
    inline constexpr const char *METHOD_DELETE = "DELETE";
    inline constexpr const char *ARGS_DELIMITER = "?";

    inline constexpr const char *CMD_LOGIN = "login";
    inline constexpr const char *CMD_LOGOUT = "logout";
    inline constexpr const char *CMD_CREATE_TOURNAMENT = "create_tournament";
    inline constexpr const char *CMD_START_TOURNAMENT = "start_tournament";
    inline constexpr const char *CMD_CREATE_TEAM = "create_team";
    inline constexpr const char *CMD_INVITE = "invite";
    inline constexpr const char *CMD_ACCEPT_INVITATION = "accept_invitation";
    inline constexpr const char *CMD_REJECT_INVITATION = "reject_invitation";
    inline constexpr const char *CMD_REGISTER = "register";
    inline constexpr const char *CMD_LINEUP = "lineup";
    inline constexpr const char *CMD_SET_STRATEGY = "set_strategy";
    inline constexpr const char *CMD_START_MATCH = "start_match";
    inline constexpr const char *CMD_TOURNAMENTS = "tournaments";
    inline constexpr const char *CMD_CUPS = "cups";
    inline constexpr const char *CMD_PARTICIPANTS = "participants";
    inline constexpr const char *CMD_TEAMS = "teams";
    inline constexpr const char *CMD_INVITATIONS = "invitations";
    inline constexpr const char *CMD_MATCHES = "matches";
    inline constexpr const char *CMD_RESULT = "result";

    inline constexpr const char *ARG_USERNAME = "username";
    inline constexpr const char *ARG_PASSWORD = "password";
    inline constexpr const char *ARG_NAME = "name";
    inline constexpr const char *ARG_FOOTBALL = "football";
    inline constexpr const char *ARG_RPS = "rps";
    inline constexpr const char *ARG_TOURNAMENT = "tournament";
    inline constexpr const char *ARG_TEAM = "team";
    inline constexpr const char *ARG_USER = "user";
    inline constexpr const char *ARG_INVITATION = "invitation";
    inline constexpr const char *ARG_CUP = "cup";
    inline constexpr const char *ARG_MATCH = "match";
    inline constexpr const char *ARG_STARTERS = "starters";
    inline constexpr const char *ARG_SUBSTITUTE = "substitute";
    inline constexpr const char *ARG_STRATEGY = "strategy";
    inline constexpr const char *ARG_MOVES = "moves";
    inline constexpr const char *ARG_MINE = "mine";

    inline constexpr const char *STRATEGY_ROCK_N_ROLL = "ROCK_N_ROLL";
    inline constexpr const char *STRATEGY_ALWAYS_ROCK = "ALWAYS_ROCK";
    inline constexpr const char *STRATEGY_ALWAYS_PAPER = "ALWAYS_PAPER";
    inline constexpr const char *STRATEGY_ALWAYS_SCISSORS = "ALWAYS_SCISSORS";
    inline constexpr const char *STRATEGY_COUNTER = "COUNTER";
    inline constexpr const char *STRATEGY_CUSTOM = "CUSTOM";

    inline constexpr char MOVE_CHAR_ROCK = 'R';
    inline constexpr char MOVE_CHAR_PAPER = 'P';
    inline constexpr char MOVE_CHAR_SCISSORS = 'S';

}

#endif