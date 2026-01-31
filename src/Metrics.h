#ifndef METRICS_H
#define METRICS_H

#include "std_threading.h"
#include <atomic>
#include <iostream>

class Metrics {
public:
  Metrics() : total_produced(0), total_consumed(0), total_wait_time_ms(0) {}

  void incrementProduced() { total_produced++; }

  void incrementConsumed() { total_consumed++; }

  void addWaitTime(long long ms) { total_wait_time_ms += ms; }

  // Thread-safe console logging
  template <typename... Args> void log(Args &&...args) {
    std::lock_guard<std::mutex> lock(console_mutex_);
    (std::cout << ... << args) << std::endl;
  }

  void printFinalStats() {
    std::lock_guard<std::mutex> lock(console_mutex_);
    std::cout << "\n==============================\n";
    std::cout << "       FINAL STATISTICS       \n";
    std::cout << "==============================\n";
    std::cout << "Total Produced: " << total_produced << "\n";
    std::cout << "Total Consumed: " << total_consumed << "\n";

    double avg_wait = (total_consumed > 0)
                          ? (double)total_wait_time_ms / total_consumed
                          : 0.0;

    std::cout << "Average Queue Wait Time: " << avg_wait << " ms\n";
    std::cout << "==============================\n";
  }

private:
  std::atomic<int> total_produced;
  std::atomic<int> total_consumed;
  std::atomic<long long> total_wait_time_ms;
  std::mutex console_mutex_;
};

#endif // METRICS_H
