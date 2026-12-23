#ifndef CSV_PARSER_HPP
#define CSV_PARSER_HPP

#include <string>
#include <unordered_map>

#include "models/User.hpp"

class CsvParser
{
public:
    static std::unordered_map<std::string, User> load_users(const std::string &file_path);

private:
    static std::string trim(const std::string &text);
    static User parse_user_line(const std::string &line);
};

#endif