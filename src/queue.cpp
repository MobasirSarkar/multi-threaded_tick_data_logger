#include "../include/queue.hpp"
#include "../include/tick.hpp"
#include "../include/utils.hpp"
#include "../include/writer.hpp"
#include <chrono>
#include <print>
#include <thread>
#include <unordered_map>

// Lock-free ring buffer queues for high-throughput streaming
SPSCQueue<Tick, 131072> tickQueue;
SPSCQueue<Tick, 131072> tickJsonQueue;

void producer(int totalTicks) {
  for (int i = 0; i < totalTicks; ++i) {
    Tick t = GenerateRandomTick();
    tickQueue.push(t);
    tickJsonQueue.push(t);
  }
}

void consumer(int totalTicks, bool visual) {
  TickFileWriter writer(getLogFilePath());
  std::string batch;
  batch.reserve(64 * 1024);
  std::unordered_map<std::string, double> lastPrices;
  int64_t accumVol = 0;

  if (visual) {
    printTableHeader();
  }

  for (int i = 0; i < totalTicks; ++i) {
    Tick t = tickQueue.pop();

    if (visual) {
      double prev = lastPrices.count(t.symbol) ? lastPrices[t.symbol] : 0.0;
      lastPrices[t.symbol] = t.price;
      accumVol += t.size;
      std::println("{}", formatTickVisual(t, prev, accumVol));
    }

    std::format_to(std::back_inserter(batch),
                   "[{:<5}] Side: {:<4} Price: {:>7.2f} Size: {:>3} Timestamp: {}\n",
                   t.symbol, t.side, t.price, t.size, formatTimestamp(t.timestamp));
    if (batch.size() >= 32 * 1024) {
      writer.write(batch);
      batch.clear();
    }
  }
  if (!batch.empty()) {
    writer.write(batch);
  }

  if (visual) {
    printTableFooter();
  }
}

void consumerJson(int totalTicks) {
  TickFileWriter writer(getJsonFilePath());
  std::string batch;
  batch.reserve(64 * 1024);

  for (int i = 0; i < totalTicks; ++i) {
    Tick t = tickJsonQueue.pop();
    std::format_to(
        std::back_inserter(batch),
        R"({{"symbol":"{}","side":"{}","price":{:.2f},"size":{},"timestamp":"{}"}})" "\n",
        t.symbol, t.side, t.price, t.size, formatTimestamp(t.timestamp));
    if (batch.size() >= 32 * 1024) {
      writer.write(batch);
      batch.clear();
    }
  }
  if (!batch.empty()) {
    writer.write(batch);
  }
}
