#include "../include/utils.hpp"
#include "../include/tick.hpp"
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

// formats the timestamp to human readble string
std::string formatTimestamp(int64_t ts) {
  auto tp = std::chrono::system_clock::time_point(std::chrono::nanoseconds(ts));
  std::time_t time = std::chrono::system_clock::to_time_t(tp);
  std::tm tm = *std::localtime(&time);

  std::ostringstream oss;
  oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
  return oss.str();
}

std::string formatTick(const Tick &t) {
  return "[" + t.symbol + "] Price: " + std::to_string(t.price) +
         " size: " + std::to_string(t.size) +
         " Timestamp: " + formatTimestamp(t.timestamp);
}

std::string formatTickJson(const Tick &t) {
  std::ostringstream oss;
  oss << "{"
      << "\"symbol\":\"" << t.symbol << "\","
      << "\"price\":" << std::fixed << std::setprecision(2) << t.price << ","
      << "\"size\":" << t.size << ","
      << "\"timestamp\":" << formatTimestamp(t.timestamp) << "}";
  return oss.str();
};
