#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <chrono>
#include <functional>
#include <iostream>
#include <string>

class Benchmark {
public:
    template <typename Func, typename... Args>
    static void measure(const std::string& label, Func func, Args&&... args) {
        using namespace std::chrono;

        // Start timer
        auto start = high_resolution_clock::now();
        // Execute the function
        func(std::forward<Args>(args)...);

        // End timer
        auto end = high_resolution_clock::now();

        // Calculate duration
        duration<double, std::nano> duration = end - start;

        // Report results
        std::cout << label << ": " << duration.count() << " ns\n";
    }
};

#endif // BENCHMARK_HPP
