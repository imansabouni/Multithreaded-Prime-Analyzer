# Multithreaded Prime Analyzer

A Linux-based C++ project that performs CPU-intensive prime number analysis using multithreading and recursive algorithms. The project evaluates CPU utilization and execution performance using Linux profiling tools such as gprof and Valgrind.

## Overview

This project was developed as part of an Operating Systems course to explore multithreading, CPU utilization, and performance analysis in Linux. The application processes a large dataset of integers, identifies prime numbers using different implementations, and compares execution performance under various thread configurations.

## Features

- CPU-intensive prime number analysis
- Multithreaded implementations (3, 5, and 8 threads)
- Recursive prime number checking
- Matrix generation for testing
- Execution time measurement
- CPU utilization analysis
- Performance profiling with gprof
- Memory analysis with Valgrind

## Technologies

- C++
- Linux
- STL (Standard Template Library)
- Multithreading (`std::thread`)
- Mutex (`std::mutex`)
- Chrono
- gprof
- Valgrind

## How It Works

1. Generate or load a matrix of integers.
2. Split the dataset across multiple threads.
3. Perform prime number detection.
4. Collect all prime numbers.
5. Measure execution time.
6. Analyze CPU performance using gprof.
7. Evaluate memory usage with Valgrind.

## Build

Compile one of the implementations using g++:

```bash
g++ prime_analyzer_8_threads.cpp -o prime_analyzer -pthread
```

Run the application:

```bash
./prime_analyzer
```

## Performance Analysis

The project was executed in a Linux environment to evaluate CPU-intensive workloads.

Profiling tools used:

- **gprof** – Function-level performance profiling
- **Valgrind** – Memory usage and execution analysis

The application was designed to maximize CPU utilization through multithreading while comparing different thread configurations.

## Purpose

The primary objective of this project is to study multithreading, synchronization, CPU utilization, and performance optimization techniques in Linux using C++.

## License

This project was developed for educational purposes.