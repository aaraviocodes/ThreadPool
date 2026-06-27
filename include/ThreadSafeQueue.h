#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

template<typename T>
class ThreadSafeQueue{

private:
    std::queue<T> q;
    std::mutex mtx;
    std::condition_variable cv;

public:

    void push(T value){
        {
        std::lock_guard<std::mutex> lock(mtx);
        q.push(std::move(value));
        }
        cv.notify_one();
    }

    void notify(){
        cv.notify_all();
    }
    size_t size(){
        std::lock_guard<std::mutex> lock(mtx);
        return q.size();
    }
    bool pop(T& task, std::atomic<bool>& stop){
        std::unique_lock<std::mutex> lock(mtx);

        cv.wait(lock,[&]{
        return stop || !q.empty();
        });

        if(stop && q.empty())
            return false;

        task = std::move(q.front());
        q.pop();

    return true;
    }
};