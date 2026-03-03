#ifndef FILESCANNER_H
#define FILESCANNER_H

#include <string>

class FileScanner {
public:
    static bool searchInFile(const std::string& filepath, const std::string& keyword);
};

#endif