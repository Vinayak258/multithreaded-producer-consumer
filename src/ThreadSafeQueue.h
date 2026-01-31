#ifndef THREAD_SAFE_QUEUE_H
#define THREAD_SAFE_QUEUE_H

#include "std_threading.h"

#include <queue>

template <typename T> class ThreadSafeQueue {
public:
  explicit ThreadSafeQueue(size_t capacity)
      : capacity_(capacity), shutdown_(false) {}

  // Pushes an item into the queue. Blocks if full.
  // Returns true if successful, false if queue is shutdown and can't push.
  bool push(const T &item) {
    std::unique_lock<std::mutex> lock(mutex_);

    // Wait until queue is not full or shutdown is triggered
    not_full_.wait(lock,
                   [this]() { return queue_.size() < capacity_ || shutdown_; });

    if (shutdown_) {
      return false;
    }

    queue_.push(item);
    lock.unlock(); // Validate unlocking before notify to reduce contention
    not_empty_.notify_one();
    return true;
  }

  // Pops an item from the queue. Blocks if empty.
  // Returns true if item retrieved, false if shutdown and empty.
  bool pop(T &item) {
    std::unique_lock<std::mutex> lock(mutex_);

    // Wait until queue is not empty or shutdown is triggered
    not_empty_.wait(lock, [this]() { return !queue_.empty() || shutdown_; });

    if (queue_.empty() && shutdown_) {
      return false;
    }

    item = queue_.front();
    queue_.pop();
    lock.unlock();
    not_full_.notify_one();
    return true;
  }

  void shutdown() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      shutdown_ = true;
    }
    not_all_.notify_all(); // Wake up any waiting consumers/producers
    not_full_.notify_all();
    not_empty_.notify_all();
  }

  size_t size() {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.size();
  }

  bool empty() {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
  }

private:
  std::queue<T> queue_;
  mutable std::mutex mutex_;
  std::condition_variable not_full_;
  std::condition_variable not_empty_;
  std::condition_variable not_all_; // General purpose notification
  size_t capacity_;
  bool shutdown_;
};

#endif // THREAD_SAFE_QUEUE_H
