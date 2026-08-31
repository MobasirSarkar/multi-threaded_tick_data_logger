#include "../include/tick.hpp"
#include <chrono>
#include <random>
#include <string>

struct SymbolConfig {
  std::string symbol;
  double basePrice;
};

static const SymbolConfig SYMBOLS[] = {
    {"AAPL", 185.50},
    {"NVDA", 125.80},
    {"MSFT", 420.30},
    {"TSLA", 215.10},
    {"GOOGL", 165.75},
    {"AMZN", 180.20},
};

Tick GenerateTick(const std::string &symbol, double basePrice) {
  static thread_local std::mt19937 rng(std::random_device{}());
  std::uniform_real_distribution<double> priceDist(-2.5, 2.5);
  std::uniform_int_distribution<int> sizeDist(1, 100);
  std::uniform_int_distribution<int> sideDist(0, 1);

  Tick t;
  t.symbol = symbol;
  t.price = basePrice + priceDist(rng);
  t.size = sizeDist(rng);
  t.side = (sideDist(rng) == 0) ? "BUY" : "SELL";
  t.timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count();
  return t;
}

Tick GenerateRandomTick() {
  static thread_local std::mt19937 rng(std::random_device{}());
  std::uniform_int_distribution<size_t> symDist(0, std::size(SYMBOLS) - 1);
  const auto &cfg = SYMBOLS[symDist(rng)];
  return GenerateTick(cfg.symbol, cfg.basePrice);
}
