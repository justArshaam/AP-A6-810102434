#include "core/CsvParser.hpp"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "core/Constants.hpp"

std::unordered_map<std::string, User> CsvParser::load_users(const std::string &file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("Cannot open users file: " + file_path);
    }

    std::unordered_map<std::string, User> users;
    std::string line;

    if (!std::getline(file, line))
    {
        return users;
    }

    while (std::getline(file, line))
    {
        std::string cleaned = trim(line);
        if (cleaned.empty())
        {
            continue;
        }
        User user = parse_user_line(cleaned);
        std::string username = user.get_username();
        users.emplace(std::move(username), std::move(user));
    }

    return users;
}

std::string CsvParser::trim(const std::string &text)
{
    std::size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start])))
    {
        ++start;
    }

    std::size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1])))
    {
        --end;
    }

    return text.substr(start, end - start);
}

User CsvParser::parse_user_line(const std::string &line)
{
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string cell;

    while (std::getline(ss, cell, Constants::CSV_DELIMITER))
    {
        fields.push_back(trim(cell));
    }

    if (fields.size() != Constants::CSV_EXPECTED_COLUMNS)
    {
        throw std::runtime_error("Invalid CSV row: " + line);
    }

    UserRole role = (fields[2] == Constants::ROLE_ADMIN) ? UserRole::ADMIN : UserRole::PLAYER;

    PlayerSkills skills{
        std::stoi(fields[3]),
        std::stoi(fields[4]),
        std::stoi(fields[5]),
        std::stoi(fields[6]),
        std::stoi(fields[7])};

    return User(fields[0], fields[1], role, skills);
}