#include "std_threading.h"
#include <chrono>
#include <iostream>
#include <vector>


#include "Consumer.h"
#include "Metrics.h"
#include "Producer.h"
#include "Task.h"
#include "ThreadSafeQueue.h"


int main() {
  // Configuration
  const int NUM_PRODUCERS = 3;
  const int NUM_CONSUMERS = 2;
  const int QUEUE_CAPACITY = 10;
  const int RUNTIME_SECONDS = 30;

  // Shared Resources
  ThreadSafeQueue<Task> queue(QUEUE_CAPACITY);
  Metrics metrics;

  std::cout << "Starting Producer-Consumer System..." << std::endl;
  std::cout << "Producers: " << NUM_PRODUCERS
            << ", Consumers: " << NUM_CONSUMERS << std::endl;
  std::cout << "Queue Capacity: " << QUEUE_CAPACITY << std::endl;
  std::cout << "Running for " << RUNTIME_SECONDS << " seconds..." << std::endl;
  std::cout << "------------------------------------------------" << std::endl;

  // Create and start Producers
  std::vector<std::unique_ptr<Producer>> producers;
  for (int i = 0; i < NUM_PRODUCERS; ++i) {
    producers.push_back(std::make_unique<Producer>(i + 1, queue, metrics));
    producers.back()->start();
  }

  // Create and start Consumers
  std::vector<std::unique_ptr<Consumer>> consumers;
  for (int i = 0; i < NUM_CONSUMERS; ++i) {
    consumers.push_back(std::make_unique<Consumer>(i + 1, queue, metrics));
    consumers.back()->start();
  }

  // Run for specified duration
  std::this_thread::sleep_for(std::chrono::seconds(RUNTIME_SECONDS));

  std::cout << "\nInitiating graceful shutdown..." << std::endl;

  // 1. Signal shutdown to the queue (wakes up all waiting threads)
  queue.shutdown();

  // 2. Wait for producers to finish (they will exit when queue push fails)
  for (auto &p : producers) {
    p->join();
  }

  // 3. Wait for consumers to finish (they will exit when queue is empty AND
  // shutdown)
  for (auto &c : consumers) {
    c->join();
  }

  std::cout << "System shutting down gracefully..." << std::endl;

  // Print Final Metrics
  metrics.printFinalStats();

  return 0;
}
