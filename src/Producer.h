#ifndef PRODUCER_H
#define PRODUCER_H

#include "Metrics.h"
#include "Task.h"
#include "ThreadSafeQueue.h"
#include "std_threading.h"
#include <chrono>
#include <random>
#include <vector>


class Producer {
public:
  Producer(int id, ThreadSafeQueue<Task> &queue, Metrics &metrics)
      : id_(id), queue_(queue), metrics_(metrics), running_(true) {}

  void start() { thread_ = std::thread(&Producer::run, this); }

  void join() {
    if (thread_.joinable()) {
      thread_.join();
    }
  }

private:
  void run() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> sleep_dist(
        100, 500); // Random sleep between tasks
    std::uniform_int_distribution<int> workload_dist(
        50, 200); // Random task duration

    int task_counter = 0;

    while (true) {
      // Simulate time between task creation
      std::this_thread::sleep_for(std::chrono::milliseconds(sleep_dist(rng)));

      int task_id =
          id_ * 10000 + (++task_counter); // Simple unique ID generation
      int duration = workload_dist(rng);
      Task task(task_id, duration);

      // Try to push to queue
      if (!queue_.push(task)) {
        // Returns false if queue is shutdown
        break;
      }

      metrics_.incrementProduced();
      metrics_.log("[Producer-", id_, "] Produced Task #", task.id,
                   " | Queue Size: ", queue_.size());
    }
  }

  int id_;
  ThreadSafeQueue<Task> &queue_;
  Metrics &metrics_;
  std::thread thread_;
  bool running_;
};

#endif // PRODUCER_H
