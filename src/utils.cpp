#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "../include/utils.hpp"
#include "../include/tick.hpp"
#include <chrono>
#include <cstdint>
#include <format>
#include <print>
#include <string>

std::string formatTimestamp(int64_t ts) {
  int64_t sec = ts / 1'000'000'000LL;
  thread_local int64_t lastSec = -1;
  thread_local char cachedStr[32];
  thread_local size_t cachedLen = 0;

  if (sec != lastSec) {
    lastSec = sec;
    std::time_t time = static_cast<std::time_t>(sec);
    std::tm tm{};
#if defined(_WIN32) || defined(_MSC_VER)
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif
    cachedLen = std::snprintf(cachedStr, sizeof(cachedStr),
                              "%04d-%02d-%02d %02d:%02d:%02d",
                              tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
                              tm.tm_hour, tm.tm_min, tm.tm_sec);
  }
  return std::string(cachedStr, cachedLen);
}

std::string formatTimestampMillis(int64_t ts) {
  int64_t sec = ts / 1'000'000'000LL;
  int millis = static_cast<int>((ts / 1'000'000LL) % 1000LL);
  return std::format("{}.{:03d}", formatTimestamp(ts), millis);
}

std::string formatTick(const Tick &t) {
  return std::format("[{:<5}] Side: {:<4} Price: {:>7.2f} Size: {:>3} Timestamp: {}",
                     t.symbol, t.side, t.price, t.size,
                     formatTimestamp(t.timestamp));
}

std::string formatTickJson(const Tick &t) {
  return std::format(
      R"({{"symbol":"{}","side":"{}","price":{:.2f},"size":{},"timestamp":"{}"}})",
      t.symbol, t.side, t.price, t.size, formatTimestamp(t.timestamp));
}

std::string formatTickVisual(const Tick &t, double prevPrice, int64_t accumVol) {
  double diff = (prevPrice > 0.0) ? (t.price - prevPrice) : 0.0;
  return std::format("{:<23}  {:<5}  {:<4}  {:>9.2f}  {:>+7.2f}  {:>5}  {:>10}",
                     formatTimestampMillis(t.timestamp), t.symbol, t.side,
                     t.price, diff, t.size, accumVol);
}

void printTableHeader() {
  std::println("{:<23}  {:<5}  {:<4}  {:>9}  {:>7}  {:>5}  {:>10}",
               "TIMESTAMP", "SYM", "SIDE", "PRICE", "CHG", "SIZE", "ACC_VOL");
  std::println("{}", std::string(70, '-'));
}

void printTableFooter() {
  std::println("{}", std::string(70, '-'));
}
