#pragma once
#include "tick.hpp"
#include <cstdint>
#include <string>
std::string formatTimestamp(int64_t ts);
std::string formatTimestampMillis(int64_t ts);
std::string formatTick(const Tick &t);
std::string formatTickJson(const Tick &t);
std::string formatTickVisual(const Tick &t, double prevPrice, int64_t accumVol);
void printTableHeader();
void printTableFooter();
