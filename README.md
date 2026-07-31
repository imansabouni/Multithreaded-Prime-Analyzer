# Multithreaded Prime Analyzer

A C++ application that analyzes prime numbers using multithreading and recursive algorithms. The project compares different thread configurations and measures execution performance while processing a large dataset.

## Overview

This project reads a matrix of numbers from a text file and identifies prime numbers using different implementations. It includes multiple multithreaded versions, a recursive implementation, and performance analysis using profiling tools.

## Features

- Prime number detection
- Multithreaded processing
- Recursive prime checking
- Matrix generation
- Performance measurement
- Execution time comparison
- gprof profiling reports
- Valgrind analysis report

## Technologies

- C++
- STL (Standard Template Library)
- Multithreading (`std::thread`)
- Mutex (`std::mutex`)
- Chrono
- gprof
- Valgrind

## Project Structure

```text
Multithreaded-Prime-Analyzer/
├── prime_analyzer_3_threads.cpp
├── prime_analyzer_5_threads.cpp
├── prime_analyzer_8_threads.cpp
├── recursive_prime_analyzer.cpp
├── generate_matrix.cpp
├── gprof_3_threads.txt
├── gprof_5_threads.txt
├── gprof_8_threads.txt
├── valgrind_8_threads.txt
├── matrix.txt
└── README.md
```

## How It Works

1. Generate or load a matrix of integers.
2. Divide the dataset among multiple threads.
3. Check each number for primality.
4. Collect all prime numbers.
5. Calculate execution time.
6. Compare different implementations using profiling reports.

## Build

Compile with:

```bash
g++ prime_analyzer_8_threads.cpp -o prime_analyzer -pthread
```

Run:

```bash
./prime_analyzer
```

## Purpose

This project was developed to explore multithreading, recursive algorithms, synchronization using mutexes, and performance optimization techniques in C++.

## License

This project is intended for educational purposes.
