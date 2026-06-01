#ifndef ROT13_H
#define ROT13_H

#include <string>

class ROT13 {
public:
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
    void processFile(const std::string& inputFileName,
        const std::string& outputFileName,
        const std::string& mode);
};

#endif