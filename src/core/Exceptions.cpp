#include "exceptions/Exceptions.hpp"

#include "core/Constants.hpp"

BadRequestException::BadRequestException()
    : AppException(Constants::RESP_BAD_REQUEST) {}

NotFoundException::NotFoundException()
    : AppException(Constants::RESP_NOT_FOUND) {}

PermissionDeniedException::PermissionDeniedException()
    : AppException(Constants::RESP_PERMISSION_DENIED) {}