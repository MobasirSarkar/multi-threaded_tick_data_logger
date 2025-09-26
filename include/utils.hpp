#pragma once
#include "tick.hpp"
#include <cstdint>
#include <string>
std::string formatTimestamp(int64_t ts);
std::string formatTick(const Tick &t);
std::string formatTickJson(const Tick &t);
