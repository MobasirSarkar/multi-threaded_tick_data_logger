#include "../include/tick.hpp"
#include <chrono>
#include <cstdlib>
#include <random>
#include <string>

Tick GenerateTick(const std::string &symbol, double basePrice) {
  static std::mt19937 rng(std::random_device{}());
  std::uniform_real_distribution<double> priceDist(-5.0, 5.0);
  std::uniform_int_distribution<int> sizeDist(1, 100);
  Tick t;
  t.symbol = symbol;
  t.price = basePrice + priceDist(rng);
  t.size = sizeDist(rng);
  t.timestamp = std::chrono::system_clock::now().time_since_epoch().count();
  return t;
}
