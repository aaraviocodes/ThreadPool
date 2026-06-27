# ThreadPool: High-Performance C++17 Thread Pool

ThreadPool is a lightweight, reusable **C++17 thread pool** designed to efficiently execute large numbers of concurrent tasks by reusing a fixed set of worker threads instead of creating a new operating system thread for every task.

It provides a modern asynchronous task execution API built using:

* Thread-safe Task Queue
* Worker Thread Pool
* Condition Variables
* Futures & Packaged Tasks
* Runtime Telemetry

---

## Benchmark Results

Stress Test: **CPU-bound computation tasks** executed using either a new OS thread per task or the thread pool.

|  Tasks | New Thread Per Task | Thread Pool |           Speedup |
| -----: | ------------------: | ----------: | ----------------: |
|  1,000 |              720 ms |       87 ms |  **8.28× Faster** |
| 10,000 |             5245 ms |      507 ms | **10.35× Faster** |
| 50,000 |            24901 ms |     2180 ms | **11.42× Faster** |

### Telemetry (50,000 Task Benchmark)

```text
==============================
ThreadPool Statistics
==============================
Workers          : 20
Tasks Submitted  : 50000
Tasks Completed  : 50000
Peak Queue Size  : 48978
==============================
```

---

## Architecture

```text
                  User Tasks
                       │
          enqueue() / submit()
                       │
                       ▼
          +------------------------+
          |  Thread-Safe Queue     |
          +------------------------+
                       │
          Condition Variable Wakeup
                       │
                       ▼
      +--------------------------------+
      |        Worker Thread Pool       |
      |  Thread 1  Thread 2 ... Thread N|
      +--------------------------------+
                       │
                Execute Tasks
                       │
                       ▼
      Futures (submit) / Fire-and-Forget
```

---

## Features

### Thread-Safe Queue

* Mutex-protected task queue
* Condition variable synchronization
* Safe producer-consumer implementation
* Multiple producers and consumers supported

### Worker Thread Pool

* Fixed-size worker pool
* Configurable thread count
* Thread reuse eliminates repeated thread creation overhead
* Graceful shutdown through atomic stop flag

### Task Scheduling

* Fire-and-forget execution via `enqueue()`
* Asynchronous execution via `submit()`
* Generic task support using `std::function`
* Supports arbitrary callable objects (functions, lambdas, functors)

### Futures & Async Results

* Built using `std::packaged_task`
* Automatic return type deduction
* Result retrieval using `std::future`
* Exception propagation through futures

### Runtime Telemetry

* Tasks Submitted
* Tasks Completed
* Worker Count
* Peak Queue Size

---

## Build & Run

```bash
g++ -O3 -std=c++17 benchmark.cpp -pthread -o benchmark

./benchmark
```

For a quick demonstration of the API:

```bash
g++ -O3 -std=c++17 demo.cpp -pthread -o demo

./demo
```

---

## Example Usage

```cpp
ThreadPool pool;

auto future = pool.submit([] {
    return 21 * 2;
});

std::cout << future.get() << std::endl;

pool.enqueue([] {
    std::cout << "Fire-and-forget task\n";
});
```

---

## Engineering Trade-Offs

### Advantages

* Eliminates repeated thread creation overhead
* Efficient task scheduling through worker thread reuse
* Generic task execution API
* Supports asynchronous return values with futures
* Thread-safe producer-consumer architecture
* Built-in runtime telemetry
* Scales efficiently under high task loads

### Limitations

* Fixed number of worker threads
* FIFO scheduling (no priority scheduling)
* Designed for CPU-bound workloads with independent tasks

---

## Ideal Use Cases

* High-performance backend services
* Parallel batch processing
* Simulation engines
* Game engine job systems
* Data processing pipelines
* Scientific computing
* CPU-bound concurrent workloads

---

## Future Improvements

* Priority-based task scheduling
* Work-stealing scheduler
* Dynamic thread pool resizing
* Task cancellation
* Pause and resume support
* Timeout-aware task execution

---

## License

Educational and research purposes.
