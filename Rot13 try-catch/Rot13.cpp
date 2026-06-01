#include "ROT13.h"
#include <cctype>
#include <fstream>
#include <stdexcept>

static std::string transform(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            char base = std::isupper(ch) ? 'A' : 'a';
            ch = static_cast<char>((ch - base + 13) % 26 + base);
        }
    }
    return result;
}

std::string ROT13::encrypt(const std::string& text) {
    return transform(text);
}

std::string ROT13::decrypt(const std::string& text) {
    return transform(text);
}

void ROT13::processFile(const std::string& inputFileName,
    const std::string& outputFileName,
    const std::string& mode) {
    std::ifstream inFile(inputFileName);
    if (!inFile.is_open()) {
        throw std::runtime_error("Не удалось открыть входной файл");
    }

    std::string content;
    std::string line;
    while (std::getline(inFile, line)) {
        content += line + "\n";
    }
    inFile.close();

    if (content.empty()) {
        throw std::runtime_error("Файл пуст");
    }

    if (!content.empty() && content.back() == '\n')
        content.pop_back();

    std::string result;
    if (mode == "encrypt") {
        result = encrypt(content);
    }
    else if (mode == "decrypt") {
        result = decrypt(content);
    }
    else {
        throw std::runtime_error("Неверный режим");
    }

    std::ofstream outFile(outputFileName);
    if (!outFile.is_open()) {
        throw std::runtime_error("Не удалось создать выходной файл");
    }
    outFile << result;
    outFile.close();
}