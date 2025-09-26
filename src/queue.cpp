#include "../include/queue.hpp"
#include "../include/tick.hpp"
#include "../include/writer.hpp"
#include <chrono>
#include <thread>

// global queue
CPQueue<Tick> tickQueue;

// json queue
CPQueue<Tick> tickJsonQueue;

void producer();
void consumer();
void consumerJson();

void producer() {
  for (int i = 0; i < 1000; i++) {
    Tick t = GenerateTick("AAPL", 150.0);
    tickQueue.push(t);
    tickJsonQueue.push(t);
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
};

void consumer() {
  for (int i = 0; i < 1000; i++) {
    Tick t = tickQueue.pop();
    writeTick(t);
  }
}

void consumerJson() {
  for (int i = 0; i < 1000; i++) {
    Tick t = tickJsonQueue.pop();
    writeTickJson(t);
  }
}
