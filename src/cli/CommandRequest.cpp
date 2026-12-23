#include "cli/CommandRequest.hpp"

#include <cctype>
#include <stdexcept>
#include <utility>

#include "exceptions/Exceptions.hpp"

CommandRequest::CommandRequest(
    std::string method,
    std::string command,
    std::unordered_map<std::string, std::string> args)
    : method_(std::move(method)),
      command_(std::move(command)),
      args_(std::move(args)) {}

const std::string &CommandRequest::get_method() const
{
    return method_;
}

const std::string &CommandRequest::get_command() const
{
    return command_;
}

bool CommandRequest::has_arg(const std::string &key) const
{
    return args_.find(key) != args_.end();
}

const std::string &CommandRequest::require_arg(const std::string &key) const
{
    auto it = args_.find(key);
    if (it == args_.end())
    {
        throw BadRequestException();
    }
    return it->second;
}

std::optional<std::string> CommandRequest::get_optional_arg(const std::string &key) const
{
    auto it = args_.find(key);
    if (it == args_.end())
    {
        return std::nullopt;
    }
    return it->second;
}

int CommandRequest::require_positive_int(const std::string &key) const
{
    const std::string &raw = require_arg(key);
    if (raw.empty())
    {
        throw BadRequestException();
    }
    for (char ch : raw)
    {
        if (!std::isdigit(static_cast<unsigned char>(ch)))
        {
            throw BadRequestException();
        }
    }
    try
    {
        int value = std::stoi(raw);
        if (value <= 0)
        {
            throw BadRequestException();
        }
        return value;
    }
    catch (const std::out_of_range &)
    {
        throw BadRequestException();
    }
    catch (const std::invalid_argument &)
    {
        throw BadRequestException();
    }
}

bool CommandRequest::require_binary_flag(const std::string &key) const
{
    const std::string &raw = require_arg(key);
    if (raw == "1")
    {
        return true;
    }
    if (raw == "0")
    {
        return false;
    }
    throw BadRequestException();
}