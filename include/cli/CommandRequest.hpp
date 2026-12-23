#ifndef COMMAND_REQUEST_HPP
#define COMMAND_REQUEST_HPP

#include <optional>
#include <string>
#include <unordered_map>

class CommandRequest
{
public:
    CommandRequest(
        std::string method,
        std::string command,
        std::unordered_map<std::string, std::string> args);

    const std::string &get_method() const;
    const std::string &get_command() const;

    bool has_arg(const std::string &key) const;
    const std::string &require_arg(const std::string &key) const;
    std::optional<std::string> get_optional_arg(const std::string &key) const;
    int require_positive_int(const std::string &key) const;
    std::optional<int> get_optional_positive_int(const std::string &key) const;
    bool require_binary_flag(const std::string &key) const;

    static std::optional<int> try_parse_positive_int(const std::string &raw);

private:
    std::string method_;
    std::string command_;
    std::unordered_map<std::string, std::string> args_;
};

#endif