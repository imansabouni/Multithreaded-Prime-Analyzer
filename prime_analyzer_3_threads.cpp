#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <thread>
#include <mutex>
#include <numeric>
#include <algorithm>
#include <chrono>

std::mutex mtx;
std::vector<int> primes;

bool is_prime(int num) {
    if (num <= 1) return false;
    for (int i = 2; i <= std::sqrt(num); ++i)
        if (num % i == 0) return false;
    return true;
}

void process_chunk(const std::vector<int>& data, size_t start, size_t end) {
    std::vector<int> local_primes;
    for (size_t i = start; i < end; ++i) {
        if (is_prime(data[i]))
            local_primes.push_back(data[i]);
    }
    std::lock_guard<std::mutex> lock(mtx);
    primes.insert(primes.end(), local_primes.begin(), local_primes.end());
}

int main() {
    std::ifstream infile("matrix.txt");
    std::vector<int> numbers;
    int num;
    while (infile >> num)
        numbers.push_back(num);

    int thread_count = 3; // 

    auto start_time = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    size_t chunk_size = numbers.size() / thread_count;

    for (int i = 0; i < thread_count; ++i) {
        size_t start = i * chunk_size;
        size_t end = (i == thread_count - 1) ? numbers.size() : start + chunk_size;
        threads.emplace_back(process_chunk, std::ref(numbers), start, end);
    }

    for (auto& t : threads) t.join();

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end_time - start_time;

    if (!primes.empty()) {
        int max_val = *std::max_element(primes.begin(), primes.end());
        int min_val = *std::min_element(primes.begin(), primes.end());
        double avg = std::accumulate(primes.begin(), primes.end(), 0.0) / primes.size();

        double sum_sq_diff = 0.0;
        for (int p : primes) sum_sq_diff += (p - avg) * (p - avg);
        double std_dev = std::sqrt(sum_sq_diff / primes.size());

        std::cout << "Asal Sayı Adedi: " << primes.size() << "\n";
        std::cout << "Ortalama: " << avg << "\n";
        std::cout << "Min: " << min_val << "\n";
        std::cout << "Max: " << max_val << "\n";
        std::cout << "Standart Sapma: " << std_dev << "\n";
    } else {
        std::cout << "Asal sayı bulunamadı.\n";
    }

    std::cout << "İşlem Süresi (sn): " << duration.count() << "\n";

    return 0;
} 
