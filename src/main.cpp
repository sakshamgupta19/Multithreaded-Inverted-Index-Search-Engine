#include "SearchManager.h"
#include <iostream>
#include<chrono>

int main() {
    std::string directory;
    std::string keyword;

    std::cout << "Enter directory path: ";
    std::getline(std::cin, directory);

    std::cout << "Enter keyword to search: ";
    std::getline(std::cin, keyword);

    SearchManager manager(4, keyword); // 4 threads
    manager.searchDirectory(directory);

    std::cout << "Searching..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));

    return 0;
}