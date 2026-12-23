#ifndef ID_GENERATOR_HPP
#define ID_GENERATOR_HPP

#include "core/Constants.hpp"

class IdGenerator
{
public:
    IdGenerator() : next_id_(Constants::INITIAL_ID) {}

    int next()
    {
        return next_id_++;
    }

private:
    int next_id_;
};

#endif