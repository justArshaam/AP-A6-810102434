#ifndef COMMAND_PARSER_HPP
#define COMMAND_PARSER_HPP

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "cli/CommandRequest.hpp"

struct ParsedHeader
{
    std::string method;
    std::string command;
    std::vector<std::string> remaining_tokens;
};

class CommandParser
{
public:
    static std::optional<ParsedHeader> parse_header(const std::string &line);
    static CommandRequest build_request(const ParsedHeader &header);

private:
    static std::vector<std::string> tokenize(const std::string &line);
    static bool is_valid_method(const std::string &method);
};

#endif