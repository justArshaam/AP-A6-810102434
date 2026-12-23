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
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGIN}] = &CommandHandler::handle_login;
    handlers_[{Constants::METHOD_POST, Constants::CMD_LOGOUT}] = &CommandHandler::handle_logout;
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