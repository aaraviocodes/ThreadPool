#pragma once

#include <iostream>
#include <thread>
#include <functional>
#include <atomic>
#include <vector>
#include <future>
#include <type_traits>
#include <mutex>
#include <stdexcept>
#include <algorithm>

#include "../include/ThreadSafeQueue.h"

class ThreadPool{
    private:
        ThreadSafeQueue<std::function<void()>> tasks;
        std::vector<std::thread> workers;
        std::atomic<bool> stop{false};

        std::atomic<size_t> tasksSubmitted{0};
        std::atomic<size_t> tasksCompleted{0};
        std::atomic<size_t> peakQueueSize{0};

        std::mutex stateMutex;

    public:

        ThreadPool(size_t numThreads = std::thread::hardware_concurrency()){

            if(numThreads == 0)
                numThreads = 1;

            for(int i=0;i<numThreads;i++){
                workers.emplace_back(&ThreadPool::workerLoop, this);
            }
        }

        void workerLoop(){
            while(true){
                std::function<void()> task;

                if(!tasks.pop(task, stop))
                    break;

                try{
                    task();
                    ++tasksCompleted;
                }
                catch(...){
                    // Prevent one task from terminating the worker.
                }
            }
        }

        ~ThreadPool(){
            {
                std::lock_guard<std::mutex> lock(stateMutex);

                if(stop)
                    return;

                stop=true;
            }

            tasks.notify();

            for(auto& t:workers){
                if(t.joinable()){
                    t.join();
                }
            }
        }

        void enqueue(std::function<void()> task){

            {
                std::lock_guard<std::mutex> lock(stateMutex);

                if(stop){
                    throw std::runtime_error(
                        "Cannot enqueue task after shutdown."
                    );
                }

                tasks.push(std::move(task));
                ++tasksSubmitted;
            }

            size_t currentSize = tasks.size();

            size_t currentPeak = peakQueueSize.load();

            while(currentSize > currentPeak &&
                  !peakQueueSize.compare_exchange_weak(
                      currentPeak,
                      currentSize
                  ));

        }
        
        template<typename F>
        auto submit(F&& f)
            -> std::future<std::invoke_result_t<F>>
        {
             using ReturnType = std::invoke_result_t<F>;

             auto task = std::make_shared<std::packaged_task<ReturnType()>>(
            std::forward<F>(f)
            );

             std::future<ReturnType> result = task->get_future();

             enqueue([task]()
            {
             (*task)();
            });

             return result;
        }

        void printStats() const{
            std::cout << "\n==============================\n";
            std::cout << "ThreadPool Statistics\n";
            std::cout << "==============================\n";

            std::cout << "Workers          : "
                      << workers.size() << '\n';

            std::cout << "Tasks Submitted  : "
                      << tasksSubmitted.load() << '\n';

            std::cout << "Tasks Completed  : "
                      << tasksCompleted.load() << '\n';

            std::cout << "Peak Queue Size  : "
                      << peakQueueSize.load() << '\n';

            std::cout << "==============================\n";
        }
};
