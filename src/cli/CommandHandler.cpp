#include "cli/CommandHandler.hpp"

#include "cli/CommandParser.hpp"
#include "core/Constants.hpp"
#include "exceptions/Exceptions.hpp"

CommandHandler::CommandHandler(UTournamentSystem &system)
    : system_(system)
{
    register_commands();
}

void CommandHandler::register_commands()
{
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGIN}] =
        &CommandHandler::handle_login;
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGOUT}] =
        &CommandHandler::handle_logout;
    handlers_[{Constants::METHOD_POST, Constants::CMD_CREATE_TOURNAMENT}] =
        &CommandHandler::handle_create_tournament;
    handlers_[{Constants::METHOD_POST, Constants::CMD_START_TOURNAMENT}] =
        &CommandHandler::handle_start_tournament;
    handlers_[{Constants::METHOD_POST, Constants::CMD_CREATE_TEAM}] =
        &CommandHandler::handle_create_team;
    handlers_[{Constants::METHOD_POST, Constants::CMD_INVITE}] =
        &CommandHandler::handle_invite;
    handlers_[{Constants::METHOD_POST, Constants::CMD_ACCEPT_INVITATION}] =
        &CommandHandler::handle_accept_invitation;
    handlers_[{Constants::METHOD_POST, Constants::CMD_REJECT_INVITATION}] =
        &CommandHandler::handle_reject_invitation;
    handlers_[{Constants::METHOD_POST, Constants::CMD_REGISTER}] =
        &CommandHandler::handle_register;
}

std::optional<std::string> CommandHandler::execute_line(const std::string &line)
{
    try
    {
        auto header = CommandParser::parse_header(line);
        if (!header.has_value())
        {
            return std::nullopt;
        }

        CommandKey key{header->method, header->command};
        auto it = handlers_.find(key);
        if (it == handlers_.end())
        {
            throw NotFoundException();
        }

        CommandRequest request = CommandParser::build_request(*header);
        return (this->*(it->second))(request);
    }
    catch (const AppException &ex)
    {
        return ex.what();
    }
}

std::string CommandHandler::handle_login(const CommandRequest &request)
{
    const std::string &username = request.require_arg(Constants::ARG_USERNAME);
    const std::string &password = request.require_arg(Constants::ARG_PASSWORD);
    system_.login(username, password);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_logout(const CommandRequest &request)
{
    (void)request;
    system_.logout();
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_create_tournament(const CommandRequest &request)
{
    const std::string &name = request.require_arg(Constants::ARG_NAME);
    bool has_football = request.require_binary_flag(Constants::ARG_FOOTBALL);
    bool has_rps = request.require_binary_flag(Constants::ARG_RPS);
    system_.create_tournament(name, has_football, has_rps);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_start_tournament(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    system_.start_tournament(tournament_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_create_team(const CommandRequest &request)
{
    int tournament_id = request.require_positive_int(Constants::ARG_TOURNAMENT);
    const std::string &name = request.require_arg(Constants::ARG_NAME);
    system_.create_team(tournament_id, name);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_invite(const CommandRequest &request)
{
    int team_id = request.require_positive_int(Constants::ARG_TEAM);
    const std::string &username = request.require_arg(Constants::ARG_USER);
    system_.invite(team_id, username);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_accept_invitation(const CommandRequest &request)
{
    int invitation_id = request.require_positive_int(Constants::ARG_INVITATION);
    system_.accept_invitation(invitation_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_reject_invitation(const CommandRequest &request)
{
    int invitation_id = request.require_positive_int(Constants::ARG_INVITATION);
    system_.reject_invitation(invitation_id);
    return Constants::RESP_OK;
}

std::string CommandHandler::handle_register(const CommandRequest &request)
{
    int cup_id = request.require_positive_int(Constants::ARG_CUP);
    std::optional<int> team_id = request.get_optional_positive_int(Constants::ARG_TEAM);
    system_.register_in_cup(cup_id, team_id);
    return Constants::RESP_OK;
}