#ifndef CONSUMER_H
#define CONSUMER_H

#include "Metrics.h"
#include "Task.h"
#include "ThreadSafeQueue.h"
#include "std_threading.h"
#include <chrono>


class Consumer {
public:
  Consumer(int id, ThreadSafeQueue<Task> &queue, Metrics &metrics)
      : id_(id), queue_(queue), metrics_(metrics) {}

  void start() { thread_ = std::thread(&Consumer::run, this); }

  void join() {
    if (thread_.joinable()) {
      thread_.join();
    }
  }

private:
  void run() {
    while (true) {
      Task task;
      // Pop blocks until task is available or queue is shutdown
      if (!queue_.pop(task)) {
        // Returns false if queue is empty AND shutdown
        break;
      }

      // Calculate wait time
      auto now = std::chrono::system_clock::now();
      auto wait_time = std::chrono::duration_cast<std::chrono::milliseconds>(
                           now - task.creation_time)
                           .count();
      metrics_.addWaitTime(wait_time);

      // Simulate task execution
      std::this_thread::sleep_for(
          std::chrono::milliseconds(task.workload_duration_ms));

      metrics_.incrementConsumed();
      metrics_.log("[Consumer-", id_, "] Consumed Task #", task.id,
                   " | Execution Time: ", task.workload_duration_ms, "ms",
                   " | Waited: ", wait_time, "ms");
    }
  }

  int id_;
  ThreadSafeQueue<Task> &queue_;
  Metrics &metrics_;
  std::thread thread_;
};

#endif // CONSUMER_H
