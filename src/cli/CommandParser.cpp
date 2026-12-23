#include "cli/CommandParser.hpp"

#include <sstream>
#include <utility>

#include "core/Constants.hpp"
#include "exceptions/Exceptions.hpp"

std::optional<ParsedHeader> CommandParser::parse_header(const std::string &line)
{
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty())
    {
        return std::nullopt;
    }

    if (!is_valid_method(tokens[0]))
    {
        throw BadRequestException();
    }

    if (tokens.size() < 2)
    {
        throw BadRequestException();
    }

    ParsedHeader header;
    header.method = std::move(tokens[0]);
    header.command = std::move(tokens[1]);
    header.remaining_tokens.assign(
        std::make_move_iterator(tokens.begin() + 2),
        std::make_move_iterator(tokens.end()));
    return header;
}

CommandRequest CommandParser::build_request(const ParsedHeader &header)
{
    const auto &tokens = header.remaining_tokens;
    if (tokens.empty() || tokens[0] != Constants::ARGS_DELIMITER)
    {
        throw BadRequestException();
    }

    if ((tokens.size() - 1) % 2 != 0)
    {
        throw BadRequestException();
    }

    std::unordered_map<std::string, std::string> args;
    for (std::size_t i = 1; i < tokens.size(); i += 2)
    {
        const std::string &key = tokens[i];
        const std::string &value = tokens[i + 1];
        if (!args.emplace(key, value).second)
        {
            throw BadRequestException();
        }
    }

    return CommandRequest(header.method, header.command, std::move(args));
}

std::vector<std::string> CommandParser::tokenize(const std::string &line)
{
    std::vector<std::string> tokens;
    std::istringstream iss(line);
    std::string token;
    while (iss >> token)
    {
        tokens.push_back(std::move(token));
    }
    return tokens;
}

bool CommandParser::is_valid_method(const std::string &method)
{
    return method == Constants::METHOD_GET ||
           method == Constants::METHOD_POST ||
           method == Constants::METHOD_PUT ||
           method == Constants::METHOD_DELETE;
}