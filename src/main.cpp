#include <iostream>
#include <stdexcept>

#include "core/CsvParser.hpp"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        return 1;
    }

    try
    {
        auto users = CsvParser::load_users(argv[1]);
        (void)users;
    }
    catch (const std::exception &ex)
    {
        std::cerr << ex.what() << '\n';
        return 1;
    }

    return 0;
}