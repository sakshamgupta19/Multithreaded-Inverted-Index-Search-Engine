#include "FileScanner.h"
#include <fstream>
#include <iostream>

bool FileScanner::searchInFile(const std::string& filepath, const std::string& keyword) {
    std::ifstream file(filepath);
    if (!file.is_open()) return false;

    std::string line;
    while (getline(file, line)) {
        if (line.find(keyword) != std::string::npos) {
            return true;
        }
    }
    return false;
}