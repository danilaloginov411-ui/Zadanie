#include "ErrorLogger.h"
#include <fstream>
#include <iostream>

void ErrorLogger::log(const std::string& errorMessage) {
    std::string logEntry = "ньхайю: " + errorMessage + "\n";
    std::cerr << logEntry;

    std::ofstream logFile("error_log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << logEntry;
        logFile.close();
    }
}

void ErrorLogger::logException(const std::exception& e, const std::string& context) {
    log("б " + context + ": " + e.what());
}