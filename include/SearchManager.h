#include "InvertedIndex.h"
#ifndef SEARCHMANAGER_H
#define SEARCHMANAGER_H

#include "ThreadPool.h"
#include <string>
#include <memory>

class SearchManager {
private:
std::unique_ptr<InvertedIndex> invertedIndex;
    std::unique_ptr<ThreadPool> pool;
    std::string keyword;

public:
    SearchManager(size_t threadCount, const std::string& keyword);
    void searchDirectory(const std::string& directoryPath);
};

#endif