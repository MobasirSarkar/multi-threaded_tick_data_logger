#pragma once

#include <atomic>
#include <cstddef>
#include <optional>
#include <utility>

#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>
#endif

// Cache-line aligned Lock-Free Single-Producer Single-Consumer (SPSC) Ring
// Buffer
template <typename T, size_t Capacity = 65536> class SPSCQueue {
  static_assert((Capacity & (Capacity - 1)) == 0,
                "Capacity must be a power of 2");

private:
  alignas(64) std::atomic<size_t> head_{0}; // Consumer read index
  alignas(64) std::atomic<size_t> tail_{0}; // Producer write index

  alignas(64) T buffer_[Capacity];

public:
  SPSCQueue() = default;
  ~SPSCQueue() = default;

  SPSCQueue(const SPSCQueue &) = delete;
  SPSCQueue &operator=(const SPSCQueue &) = delete;

  // Non-blocking try_push: returns false if buffer is full
  bool try_push(const T &item) noexcept {
    const size_t tail = tail_.load(std::memory_order_relaxed);
    const size_t head = head_.load(std::memory_order_acquire);

    if (tail - head >= Capacity) {
      return false;
    }

    buffer_[tail & (Capacity - 1)] = item;
    tail_.store(tail + 1, std::memory_order_release);
    return true;
  }

  // High-throughput push with CPU pause spinloop
  void push(const T &item) noexcept {
    while (!try_push(item)) {
#if defined(_MSC_VER) || defined(__x86_64__) || defined(__i386__)
      _mm_pause();
#endif
    }
  }

  // Non-blocking try_pop: returns nullopt if buffer is empty
  std::optional<T> try_pop() noexcept {
    const size_t head = head_.load(std::memory_order_relaxed);
    const size_t tail = tail_.load(std::memory_order_acquire);

    if (head == tail) {
      return std::nullopt;
    }

    T item = std::move(buffer_[head & (Capacity - 1)]);
    head_.store(head + 1, std::memory_order_release);
    return item;
  }

  // High-throughput pop with CPU pause spinloop
  T pop() noexcept {
    while (true) {
      auto val = try_pop();
      if (val.has_value()) {
        return std::move(*val);
      }
#if defined(_MSC_VER) || defined(__x86_64__) || defined(__i386__)
      _mm_pause();
#endif
    }
  }

  [[nodiscard]] bool empty() const noexcept {
    return head_.load(std::memory_order_relaxed) ==
           tail_.load(std::memory_order_relaxed);
  }

  [[nodiscard]] size_t size() const noexcept {
    const size_t tail = tail_.load(std::memory_order_relaxed);
    const size_t head = head_.load(std::memory_order_relaxed);
    return (tail >= head) ? (tail - head) : 0;
  }
};

void producer(int totalTicks);
void consumer(int totalTicks, bool visual = false);
void consumerJson(int totalTicks);
