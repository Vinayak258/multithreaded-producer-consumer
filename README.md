# Producer–Consumer Multithreaded System (C++)

A high-performance C++17 implementation of the Producer–Consumer pattern, designed to demonstrate thread safety, synchronization, and resource management in a concurrent environment.

## Project Overview

This system simulates a concurrent task processing engine. Multiple **Producers** generate computational tasks and submit them to a shared bounded buffer. Multiple **Consumers** concurrently retrieve and execute these tasks. The system operates for a fixed duration, handles load balancing automatically via the queue, and performs a graceful shutdown sequence to ensuring zero data loss.

## Problem Description

In concurrent systems, efficiently managing shared resources between varying rates of production and consumption is critical.
*   **Producers** must wait if the buffer is full (Backpressure).
*   **Consumers** must wait if the buffer is empty (Starvation prevention).
*   Race conditions must be prevented when accessing shared state.
*   Deadlocks must be avoided during complex state transitions (like shutdown).

This project solves these challenges using a **Thread-Safe Bounded Queue** and **Condition Variable** synchronization.

## System Architecture

```mermaid
flowchart TD
    P1[Producer Thread 1]
    P2[Producer Thread 2]
    P3[Producer Thread 3]

    Q[ThreadSafe Bounded Queue]

    C1[Consumer Thread 1]
    C2[Consumer Thread 2]

    P1 --> Q
    P2 --> Q
    P3 --> Q

    Q --> C1
    Q --> C2
```

## Component Explanation

### 1. `src/Task.h`
Represents a unit of work. Contains a unique ID, creation timestamp, and simulated workload duration.

### 2. `src/ThreadSafeQueue.h`
A template-based bounded blocking queue.
*   Uses `std::queue` for storage.
*   Uses `std::mutex` for exclusive access.
*   Uses `std::condition_variable` to signal `not_full` and `not_empty` states.

### 3. `src/Producer.h`
Generates tasks with random workloads and pushes them to the queue. Handles backpressure by blocking when the queue is full.

### 4. `src/Consumer.h`
Fetches tasks from the queue and mimics execution by sleeping for the task's duration. Blocks efficiently when no work is available.

### 5. `src/Metrics.h`
A thread-safe logging singleton. Tracks total tasks produced/consumed and manages console output to prevent text interleaving.

## Synchronization Model

The system uses **Monitor-like Synchronization**:
*   **Mutexes**: Protect shared data (`std::unique_lock` / `std::lock_guard`).
*   **Condition Variables**: Facilitate inter-thread signaling.
    *   Producers wait on `not_full` when `size == capacity`.
    *   Consumers wait on `not_empty` when `size == 0`.

## Deadlock Prevention
*   **Lock Hierarchy**: No nested locks are held across different components.
*   **Atomic Shutdown**: The shutdown state is protected by the same mutex as queue operations, ensuring threads check exit conditions immediately upon waking.

## Graceful Shutdown Flow
1.  Main thread sleeps for `RUNTIME_SECONDS`.
2.  Calls `queue.shutdown()`.
3.  Queue sets `shutdown_` flag and broadcasts `notify_all()`.
4.  Blocked producers wake up, see `shutdown_` flag, and exit.
5.  Blocked consumers wake up, see `shutdown_` flag (and empty queue), and exit.
6.  Main thread calls `join()` on all workers to ensure clean termination.

## Complexity Analysis
*   **Time Complexity**: Queue operations (`push`/`pop`) are **O(1)**.
*   **Space Complexity**: **O(K)** where K is the queue capacity.

## 🚀 How to Run the Project (Step-by-Step)

### 1. Prerequisites
You need a C++ compiler installed on your system.
*   **Windows**: MinGW (GCC) or MSVC.
*   **Linux/WSL/macOS**: GCC or Clang.

### 2. Compilation
Open your terminal (PowerShell, CMD, or Bash) in the `Multithreaded-System` folder.

**Option A: Using Make (Recommended for all OS)**
If you have `make` installed, simply run:
```bash
make
```

**Option B: Manual Compilation (Windows Users)**
If you don't have `make`, copy and run this full command:
```bash
g++ -std=c++17 -Wall -Isrc -Iinclude -Ithird_party/mingw-std-threads -D_WIN32_WINNT=0x0601 -o multithreaded_system.exe src/main.cpp
```
*Note: The flags `-I...` and `-D...` are required to link the MinGW compatibility layer.*

**Option C: Manual Compilation (Linux/Mac Users)**
```bash
g++ -std=c++17 -pthread src/main.cpp -o multithreaded_system
```

### 3. Execution
Run the created executable:

**Windows:**
```bash
.\multithreaded_system.exe
```

**Linux/Mac:**
```bash
./multithreaded_system
```

### 4. Expected Output
You will see real-time logs of tasks being produced and consumed.
```text
Starting Producer-Consumer System...
Producers: 3, Consumers: 2
Queue Capacity: 10
Running for 30 seconds...
------------------------------------------------
[Producer-1] Produced Task #10001 | Queue Size: 1
[Consumer-2] Consumed Task #10001 | Execution Time: 120ms
...
[Producer-3] Produced Task #30025 | Queue Size: 5
...
System shutting down gracefully...
Total Produced: 292
Total Consumed: 292
Average Queue Wait Time: 66.3 ms
Exit code: 0
```

## Project Structure
```
Multithreaded-System/
├── src/                # Core source code
│   ├── main.cpp
│   ├── Producer.h
│   ├── Consumer.h
│   ├── ThreadSafeQueue.h
│   ├── Task.h
│   └── Metrics.h
├── include/            # Common headers
│   └── std_threading.h
├── third_party/        # External dependencies
│   └── mingw-std-threads/
├── Makefile            # Build configuration
└── README.md           # Documentation
```

## Concepts Demonstrated
*   **C++17 Standards**: `std::make_unique`, `std::chrono`.
*   **Concurrency**: `std::thread`, `std::mutex`, `std::condition_variable`.
*   **Design Patterns**: Producer-Consumer, Monitor Object, RAII.
*   **Cross-Platform Engineering**: Handling OS-specific threading APIs.

## Future Improvements
1.  **Thread Pool**: Reuse threads instead of creating/joining per run.
2.  **Lock-Free Queue**: Use atomic operations for higher throughput.
3.  **Dynamic Scaling**: Auto-scale consumers based on queue depth.

## Author
**Vinayak Ojha**
B.Tech Computer Science Engineering (2027)
