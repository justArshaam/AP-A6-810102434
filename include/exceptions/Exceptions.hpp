#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

class AppException : public std::runtime_error
{
public:
    explicit AppException(const std::string &message)
        : std::runtime_error(message) {}
};

class BadRequestException : public AppException
{
public:
    BadRequestException();
};

class NotFoundException : public AppException
{
public:
    NotFoundException();
};

class PermissionDeniedException : public AppException
{
public:
    PermissionDeniedException();
};

#endif