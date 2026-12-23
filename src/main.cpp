#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

#include "cli/CommandHandler.hpp"
#include "core/CsvParser.hpp"
#include "core/UTournamentSystem.hpp"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        return 1;
    }

    try
    {
        auto users = CsvParser::load_users(argv[1]);
        UTournamentSystem system(std::move(users));
        CommandHandler handler(system);

        std::string line;
        while (std::getline(std::cin, line))
        {
            auto response = handler.execute_line(line);
            if (response.has_value())
            {
                std::cout << *response << '\n';
            }
        }
    }
    catch (const std::exception &ex)
    {
        std::cerr << ex.what() << '\n';
        return 1;
    }

    return 0;
}