#include "SearchManager.h"
#include "FileScanner.h"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include<vector>

std::string normalize(const std::string& word);

namespace fs = std::filesystem;

SearchManager::SearchManager(size_t threadCount, const std::string& keyword)
    : keyword(keyword)
{
    pool = std::make_unique<ThreadPool>(threadCount);
    invertedIndex = std::make_unique<InvertedIndex>();
}

void SearchManager::searchDirectory(const std::string& directoryPath) {

    // Phase 1: Build Index
    for (const auto& entry : std::filesystem::recursive_directory_iterator(directoryPath)) {

        if (entry.is_regular_file() && entry.path().extension() == ".txt") {

            std::string filepath = entry.path().string();

            pool->enqueueTask([this, filepath]() {

                std::ifstream file(filepath);
                std::string word;

                while (file >> word) {
    std::string cleaned = normalize(word);
    if (!cleaned.empty()) {
        invertedIndex->addWord(cleaned, filepath);
    }
}

            });
        }
    }


    // Wait for all indexing to finish
    pool->waitForCompletion();


   
std::istringstream queryStream(keyword);
std::string word;

std::unordered_map<std::string, int> finalScores;
bool firstWord = true;

while (queryStream >> word) {

    std::string cleaned = normalize(word);
    if (cleaned.empty()) continue;

    auto currentResults = invertedIndex->search(cleaned);

    if (firstWord) {
        finalScores = currentResults;
        firstWord = false;
    } else {
        std::unordered_map<std::string, int> intersection;

        for (const auto& [file, score] : finalScores) {
            if (currentResults.find(file) != currentResults.end()) {
                intersection[file] =
                    score + currentResults[file];
            }
        }

        finalScores = intersection;
    }
}

if (finalScores.empty()) {
    std::cout << "No results found.\n";
} else {

    std::vector<std::pair<std::string, int>> rankedResults(
        finalScores.begin(), finalScores.end());

    std::sort(rankedResults.begin(),
              rankedResults.end(),
              [](auto& a, auto& b) {
                  return a.second > b.second;
              });

    for (const auto& [file, score] : rankedResults) {
        std::cout << "Found in: "
                  << file
                  << " | Score: "
                  << score
                  << "\n";
    }
}
}