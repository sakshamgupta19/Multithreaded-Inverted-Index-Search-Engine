#ifndef INVERTEDINDEX_H
#define INVERTEDINDEX_H

#include <unordered_map>
#include <string>
#include <mutex>

class InvertedIndex {
private:
    std::unordered_map<
        std::string,
        std::unordered_map<std::string, int>
    > index;
    

    std::mutex indexMutex;

public:
    void addWord(const std::string& word,
                 const std::string& filename);

    std::unordered_map<std::string, int>
    search(const std::string& word);
};

#endif