#include "../include/queue.hpp"
#include "../include/utils.hpp"
#include <chrono>
#include <print>
#include <string>
#include <thread>

int main(int argc, char *argv[]) {
  int tickCount = 1000000;
  bool visualMode = false;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--visual" || arg == "-v") {
      visualMode = true;
    } else {
      try {
        tickCount = std::stoi(arg);
      } catch (...) {
      }
    }
  }

  if (tickCount <= 50) {
    visualMode = true;
  }

  auto startTime = std::chrono::steady_clock::now();

  {
    std::jthread pt(producer, tickCount);
    std::jthread ct(consumer, tickCount, visualMode);
    std::jthread ctj(consumerJson, tickCount);
  }

  auto endTime = std::chrono::steady_clock::now();
  auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                       endTime - startTime)
                       .count();
  double elapsedSec = elapsedMs / 1000.0;
  double rate = (elapsedSec > 0.0) ? (tickCount / elapsedSec) : 0.0;

  std::println("Processed:  {} ticks", tickCount);
  std::println("Duration:   {:.3f} s ({} ms)", elapsedSec, elapsedMs);
  std::println("Throughput: {:.2f} million ticks/sec ({:.0f} ticks/sec)",
               rate / 1'000'000.0, rate);
  std::println("Log Output: %USERPROFILE%\\dev\\cpp-data-logger\\data.log");
  std::println("JSON Output:%USERPROFILE%\\dev\\cpp-data-logger\\data.json");

  return 0;
}
