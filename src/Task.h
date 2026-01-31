#ifndef TASK_H
#define TASK_H

#include <chrono>

struct Task {
    int id;
    std::chrono::system_clock::time_point creation_time;
    int workload_duration_ms; // Simulated work in milliseconds

    Task() : id(-1), workload_duration_ms(0) {}
    Task(int id, int duration) 
        : id(id), 
          creation_time(std::chrono::system_clock::now()), 
          workload_duration_ms(duration) {}
};

#endif // TASK_H
