#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>

class AppException : public std::exception {
protected:
    char* message;
public:
    explicit AppException(const char* msg);
    AppException(const AppException& other);
    AppException& operator=(const AppException& other);
    virtual ~AppException() noexcept;
    const char* what() const noexcept override;
};

class InvalidDataException : public AppException {
public:
    explicit InvalidDataException(const char* msg);
};

class IndexException : public AppException {
public:
    explicit IndexException(const char* msg);
};

class EmptyListException : public AppException {
public:
    explicit EmptyListException(const char* msg);
};

class FileException : public AppException {
public:
    explicit FileException(const char* msg);
};

class InputEndException : public AppException {
public:
    explicit InputEndException(const char* msg);
};

#endif
