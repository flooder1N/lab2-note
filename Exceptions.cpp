#include "Exceptions.h"
#include "Utils.h"

AppException::AppException(const char* msg) : message(copyString(msg)) {}

AppException::AppException(const AppException& other)
    : std::exception(other), message(copyString(other.message)) {}

AppException& AppException::operator=(const AppException& other) {
    if (this != &other) {
        char* copy = copyString(other.message);
        delete[] message;
        message = copy;
    }
    return *this;
}

AppException::~AppException() noexcept { delete[] message; }

const char* AppException::what() const noexcept { return message; }

InvalidDataException::InvalidDataException(const char* msg) : AppException(msg) {}
IndexException::IndexException(const char* msg) : AppException(msg) {}
EmptyListException::EmptyListException(const char* msg) : AppException(msg) {}
FileException::FileException(const char* msg) : AppException(msg) {}
InputEndException::InputEndException(const char* msg) : AppException(msg) {}
