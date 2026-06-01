#ifndef ERRORLOGGER_H
#define ERRORLOGGER_H

#include <string>
#include <exception>

class ErrorLogger {
public:
    static void log(const std::string& errorMessage);
    static void logException(const std::exception& e, const std::string& context);
};

#endif