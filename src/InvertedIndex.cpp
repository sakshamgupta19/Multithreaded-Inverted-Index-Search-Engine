#include <algorithm>
#include <cctype>
#include "InvertedIndex.h"

std::string normalize(const std::string& word) {
    std::string cleaned;

    for (char c : word) {
        if (isalnum(c)) {
            cleaned += tolower(c);
        }
    }

    return cleaned;
}

void InvertedIndex::addWord(const std::string& word,
                            const std::string& filename) {
    std::lock_guard<std::mutex> lock(indexMutex);
    index[word][filename]++;
}

std::unordered_map<std::string, int>
InvertedIndex::search(const std::string& word) {

    std::lock_guard<std::mutex> lock(indexMutex);

    if (index.find(word) != index.end()) {
        return index[word];
    }

    return {};
}