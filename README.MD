# Multithreaded Inverted Index Search Engine (C++)

## Overview

A high-performance multithreaded search engine built in C++17 that constructs a concurrent inverted index to enable fast, ranked, multi-term search across large collections of text files.

The system demonstrates strong foundations in concurrency, systems programming, and performance engineering.

---

## Features

- Custom thread pool for parallel file indexing  
- Thread-safe inverted index (word → file → frequency)  
- Boolean multi-term AND queries  
- TF-IDF based ranking  
- Case-insensitive normalization & punctuation removal  
- Performance benchmarking using `std::chrono`  
- Configurable thread count  

---

## Architecture

User Query → Query Parser → Concurrent Inverted Index → TF-IDF Ranking → Sorted Results  

Files are indexed in parallel and stored as:

word → { filename → frequency }

This avoids rescanning files for every query and enables near-instant lookup.

---

## Technologies

- C++17  
- STL (`unordered_map`, `vector`)  
- `std::thread`, `std::mutex`, `std::condition_variable`  
- `std::filesystem`  
- RAII & smart pointers  

---

## Compile

g++ -std=c++17 src/*.cpp -Iinclude -o search.exe

---

## Resume Summary

Designed and optimized a multithreaded inverted-index search engine in C++ supporting Boolean multi-term queries and TF-IDF ranking with concurrent indexing and performance benchmarking.

---

Author: Saksham Gupta
