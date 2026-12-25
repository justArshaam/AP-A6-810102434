#ifndef COMMAND_HANDLER_HPP
#define COMMAND_HANDLER_HPP

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "cli/CommandRequest.hpp"
#include "core/UTournamentSystem.hpp"

class CommandHandler
{
public:
    explicit CommandHandler(UTournamentSystem &system);

    std::optional<std::string> execute_line(const std::string &line);

private:
    using HandlerFunc = std::string (CommandHandler::*)(const CommandRequest &);
    using CommandKey = std::pair<std::string, std::string>;

    void register_commands();

    static std::pair<std::string, std::string> parse_starters(const std::string &raw);
    static std::string join_lines(const std::vector<std::string> &lines);

    std::string handle_login(const CommandRequest &request);
    std::string handle_logout(const CommandRequest &request);
    std::string handle_create_tournament(const CommandRequest &request);
    std::string handle_start_tournament(const CommandRequest &request);
    std::string handle_create_team(const CommandRequest &request);
    std::string handle_invite(const CommandRequest &request);
    std::string handle_accept_invitation(const CommandRequest &request);
    std::string handle_reject_invitation(const CommandRequest &request);
    std::string handle_register(const CommandRequest &request);
    std::string handle_lineup(const CommandRequest &request);
    std::string handle_set_strategy(const CommandRequest &request);
    std::string handle_start_match(const CommandRequest &request);

    std::string handle_get_tournaments(const CommandRequest &request);
    std::string handle_get_cups(const CommandRequest &request);
    std::string handle_get_participants(const CommandRequest &request);
    std::string handle_get_teams(const CommandRequest &request);
    std::string handle_get_invitations(const CommandRequest &request);
    std::string handle_get_matches(const CommandRequest &request);
    std::string handle_get_result(const CommandRequest &request);

    UTournamentSystem &system_;
    std::map<CommandKey, HandlerFunc> handlers_;
};

#endif