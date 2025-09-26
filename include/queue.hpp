#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>
#include <utility>
#include <vector>
template <typename T> class CPQueue {
private:
  // underlying queue
  std::queue<T> cp_queue;

  // mutex for thread synchronization;
  mutable std::mutex cp_mutex;

  // condition variable for signaling
  std::condition_variable cp_cv;

public:
  CPQueue() = default;

  CPQueue(const CPQueue &) = delete;
  CPQueue(CPQueue &&) = delete;
  CPQueue operator=(const CPQueue &) = delete;
  CPQueue operator=(CPQueue &&) = delete;

  void push(const T &t) {
    {
      std::lock_guard<std::mutex> lock(cp_mutex);
      cp_queue.push(t);
    }
    cp_cv.notify_one();
  }
  template <class... Args> void emplace(Args &&...args) {
    {
      std::lock_guard<std::mutex> lock(cp_mutex);
      cp_queue.emplace(std::forward<Args>(args)...);
    }
    cp_cv.notify_one();
  }

  T pop() {
    std::unique_lock<std::mutex> lock(cp_mutex);
    cp_cv.wait(lock, [&] { return !cp_queue.empty(); });
    T value = std::move(cp_queue.front());
    cp_queue.pop();
    return value;
  }
  [[nodiscard]] bool empty() const {
    std::lock_guard<std::mutex> lock(cp_mutex);
    return cp_queue.empty();
  }

  [[nodiscard]] size_t size() const {
    std::lock_guard<std::mutex> lock(cp_mutex);
    return cp_queue.size();
  }

  std::optional<T> try_pop() {
    std::lock_guard<std::mutex> lock(cp_mutex);
    if (cp_queue.empty()) {
      return std::nullopt;
    }
    T value = std::move(cp_queue.front());
    cp_queue.pop();
    return value;
  };
  std::optional<T> front() const {
    std::lock_guard<std::mutex> lock(cp_mutex);
    if (cp_queue.empty()) {
      return std::nullopt;
    }
    return cp_queue.front();
  };
  std::vector<T> pop_batch(size_t max_items) {
    std::vector<T> result;
    std::unique_lock<std::mutex> lock(cp_mutex);
    cp_cv.wait(lock, [&] { return !cp_queue.empty(); });
    while (!cp_queue.empty() && result.size() < max_items) {
      result.push_back(std::move(cp_queue.front()));
      cp_queue.pop();
    }
    return result;
  }
};
