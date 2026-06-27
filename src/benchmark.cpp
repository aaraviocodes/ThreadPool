#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <future>

#include "../include/ThreadPool.h"

int compute(int id)
{
    volatile int result = 0;

    for(int i = 0; i < 100000; i++)
        result += (i * id) % 97;

    return result;
}

void runBenchmark(int NUM_TASKS)
{
    using namespace std::chrono;

    std::cout << "\n========================================\n";
    std::cout << "Workload : " << NUM_TASKS << " Tasks\n";
    std::cout << "========================================\n";

    // New Thread Per Task

    auto start1 = high_resolution_clock::now();

    std::vector<int> results1(NUM_TASKS);

    for(int i = 0; i < NUM_TASKS; i++)
    {
        std::thread t([&, i]()
        {
            results1[i] = compute(i);
        });

        t.join();
    }

    auto end1 = high_resolution_clock::now();

    // Thread Pool
    auto start2 = high_resolution_clock::now();

    std::vector<std::future<int>> futures;
    std::vector<int> results2(NUM_TASKS);

    futures.reserve(NUM_TASKS);

    {
        ThreadPool pool;

        for(int i = 0; i < NUM_TASKS; i++)
        {
            futures.push_back(
                pool.submit([i]()
                {
                    return compute(i);
                })
            );
        }

        for(int i = 0; i < NUM_TASKS; i++)
            results2[i] = futures[i].get();

        pool.printStats();
    }

    auto end2 = high_resolution_clock::now();

    // Verify
    bool correct = true;

    for(int i = 0; i < NUM_TASKS; i++)
    {
        if(results1[i] != results2[i])
        {
            correct = false;
            break;
        }
    }

    // Result
    auto normal =
        duration_cast<milliseconds>(end1-start1).count();

    auto pooled =
        duration_cast<milliseconds>(end2-start2).count();

    std::cout << "\nPerformance Summary\n";
    std::cout << "------------------------------\n";
    std::cout << "New Thread Per Task : "
              << normal
              << " ms\n";

    std::cout << "Thread Pool         : "
              << pooled
              << " ms\n";

    std::cout << "Speedup             : "
              << static_cast<double>(normal)/pooled
              << "x\n";

    std::cout << "Correctness         : "
              << (correct ? "PASSED" : "FAILED")
              << "\n";
}

int main()
{
    std::cout << "========================================\n";
    std::cout << "      THREAD POOL BENCHMARK\n";
    std::cout << "========================================\n";

    std::cout << "Worker Threads : "
              << std::thread::hardware_concurrency()
              << "\n";

    runBenchmark(1000);
    runBenchmark(10000);
    runBenchmark(50000);

    return 0;
}