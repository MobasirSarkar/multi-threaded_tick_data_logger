#pragma once
#include <cstdint>
#include <string>
struct Tick {
  std::string symbol;
  double price;
  int size;
  int64_t timestamp;
  std::string side{"BUY"};
};

Tick GenerateRandomTick();

Tick GenerateTick(const std::string &symbol, double basePrice);
