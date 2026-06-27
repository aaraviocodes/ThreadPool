#include <iostream>
#include <chrono>
#include <thread>
#include <vector>

#include "../include/ThreadPool.h"

int main()
{
    ThreadPool pool; // Uses hardware_concurrency()

    std::cout << "=== Fire-and-Forget Tasks ===\n";

    for(int i = 1; i <= 5; i++)
    {
        pool.enqueue([i]()
        {
            std::cout << "Task " << i
                      << " executed by thread "
                      << std::this_thread::get_id()
                      << '\n';
        });
    }

    std::cout << "\n=== Tasks Returning Values ===\n";

    auto sum = pool.submit([]()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return 15 + 27;
    });

    auto factorial = pool.submit([]()
    {
        int ans = 1;
        for(int i = 1; i <= 6; i++)
            ans *= i;
        return ans;
    });

    auto message = pool.submit([]()
    {
        return std::string("Hello from ThreadPool!");
    });

    std::cout << "15 + 27 = " << sum.get() << '\n';
    std::cout << "6! = " << factorial.get() << '\n';
    std::cout << message.get() << '\n';

    pool.printStats();

    return 0;
}