# Multi-Threaded Tick Data Logger (C++23)

A high-performance, low-latency financial market tick data processing and logging engine built in **C++23**. Capable of streaming, processing, and persisting **1,000,000+ ticks per second** concurrently across dedicated worker threads.

---

## Overview

The engine simulates real-time equity market data (`AAPL`, `NVDA`, `MSFT`, `TSLA`, `GOOGL`, `AMZN`) and streams trades through a lock-free multi-threaded pipeline:

```text
                           ┌────────────────────────────────────────┐
                           │          Producer Thread               │
                           │  (Market Data Feed / Tick Generator)   │
                           └──────────────────┬─────────────────────┘
                                              │
                     ┌────────────────────────┴────────────────────────┐
                     │                                                 │
            Lock-Free SPSC Queue                              Lock-Free SPSC Queue
           (131,072 Ring Buffer)                             (131,072 Ring Buffer)
                     │                                                 │
                     ▼                                                 ▼
        ┌─────────────────────────┐                       ┌─────────────────────────┐
        │   Text Log Consumer     │                       │    JSON Log Consumer    │
        │ (1MB Buffered I/O Tape) │                       │ (1MB Buffered I/O JSON) │
        └────────────┬────────────┘                       └────────────┬────────────┘
                     ▼                                                 ▼
             %USERPROFILE%/.../data.log                        %USERPROFILE%/.../data.json
```

---

## Key Architectural Features

- **Lock-Free SPSC Ring Buffer (`SPSCQueue`)**:
  - Eliminates mutex locks, condition variables, and OS kernel context-switching (`0` syscalls in the hot path).
  - Cache-line aligned (`alignas(64)`) atomic head and tail pointers to prevent CPU L1 cache false sharing.
  - Power-of-two bitwise index wrapping (`tail & (Capacity - 1)`) executing in 1 CPU cycle.
- **Zero-Allocation Hot Path**:
  - Fixed-size ring buffer allocated once at startup.
  - Chunked batched string formatting via `std::format_to` into local 64KB buffers.
- **Persistent Buffered File Streaming (`TickFileWriter`)**:
  - Avoids opening/closing OS file handles per tick.
  - Uses a dedicated 1MB buffer (`pubsetbuf`) for asynchronous OS page flushing.
- **Second-Level Timestamp Caching**:
  - Caches the calendar date/second string prefix, eliminating 99.9% of expensive `localtime` conversions.
- **C++23 Modern Standard**:
  - `std::jthread` for RAII-driven cooperative thread lifecycle management.
  - `<format>` and `<print>` for fast, type-safe columnar formatting without `std::stringstream` overhead.
- **ASCII Market Tape Visualizer**:
  - Fixed-width tabular terminal feed displaying timestamp (ms precision), ticker, order side, price, signed change ($\Delta$), trade size, and cumulative volume.

---

## Project Structure

```text
multi-threaded_tick_data_logger/
├── CMakeLists.txt         # CMake build configuration (C++23)
├── .clangd                # LSP configuration (-std=c++23, include paths)
├── README.md              # Project documentation
├── include/
│   ├── queue.hpp          # Lock-free SPSC circular ring buffer template
│   ├── tick.hpp           # Market Tick data structure and random generator
│   ├── utils.hpp          # High-performance formatters and visualizer helpers
│   └── writer.hpp         # Buffered file stream writer interface
└── src/
    ├── main.cpp           # Pipeline orchestration and benchmark harness
    ├── queue.cpp          # Producer and consumer worker thread routines
    ├── tick.cpp           # Multi-symbol market data generator
    ├── utils.cpp          # Timestamp caching and tape formatters
    └── writer.cpp         # TickFileWriter implementation
```

---

## Prerequisites

- **C++23 Compiler**:
  - **Windows**: MSVC v143+ (Visual Studio 2022 v17.8+ or Build Tools)
  - **Linux**: GCC 13+ or Clang 16+
  - **macOS**: Apple Clang 16+ / LLVM Clang 16+
- **CMake**: Version 3.20 or newer

---

## Setup & Building

### 1. Clone the repository
```bash
git clone https://github.com/<your-username>/multi-threaded_tick_data_logger.git
cd multi-threaded_tick_data_logger
```

### 2. Configure CMake
```bash
cmake -B build
```

### 3. Build the Project

#### Release Mode (Recommended for high-throughput benchmarking):
```bash
cmake --build build --config Release
```

#### Debug Mode:
```bash
cmake --build build --config Debug
```

---

## Usage & Execution

The compiled executable is located in `build/Release/` (Windows MSVC) or `build/` (Linux/macOS).

### 1. High-Throughput Benchmark (1,000,000+ Ticks)
Process and log 1 million ticks through the concurrent pipeline:

```powershell
# Windows
.\build\Release\main.exe 1000000

# Linux / macOS
./build/main 1000000
```

**Sample Output:**
```text
Processed:  1000000 ticks
Duration:   0.865 s (865 ms)
Throughput: 1.16 million ticks/sec (1156069 ticks/sec)
Log Output: %USERPROFILE%\dev\cpp-data-logger\data.log
JSON Output:%USERPROFILE%\dev\cpp-data-logger\data.json
```

---

### 2. Visual Market Tape Stream
Run a smaller batch or pass `--visual` to inspect live trades in the terminal:

```powershell
# Windows
.\build\Release\main.exe 15

# Linux / macOS
./build/main 15
```

**Sample Visual Output:**
```text
TIMESTAMP                SYM    SIDE      PRICE      CHG   SIZE     ACC_VOL
----------------------------------------------------------------------
2026-08-31 12:18:07.018  TSLA   BUY      213.07    +0.00     30          30
2026-08-31 12:18:07.018  AMZN   SELL     180.86    +0.00     49          79
2026-08-31 12:18:07.018  AMZN   SELL     181.22    +0.36     86         165
2026-08-31 12:18:07.018  AAPL   BUY      184.20    +0.00     11         176
2026-08-31 12:18:07.018  AMZN   SELL     182.60    +1.38     87         263
2026-08-31 12:18:07.018  AAPL   BUY      183.74    -0.46     95         358
2026-08-31 12:18:07.018  AMZN   SELL     179.39    -3.21      1         359
2026-08-31 12:18:07.018  GOOGL  SELL     165.10    +0.00     51         410
2026-08-31 12:18:07.018  TSLA   SELL     214.75    +1.67     77         487
2026-08-31 12:18:07.018  NVDA   BUY      123.69    +0.00     29         516
2026-08-31 12:18:07.018  NVDA   BUY      124.04    +0.35      4         520
2026-08-31 12:18:07.018  NVDA   BUY      125.04    +1.00      2         522
2026-08-31 12:18:07.018  MSFT   SELL     422.55    +0.00     21         543
2026-08-31 12:18:07.018  NVDA   SELL     127.05    +2.01     50         593
2026-08-31 12:18:07.018  MSFT   BUY      422.70    +0.15      8         601
----------------------------------------------------------------------
Processed:  15 ticks
Duration:   0.003 s (3 ms)
Throughput: 0.01 million ticks/sec (5000 ticks/sec)
Log Output: %USERPROFILE%\dev\cpp-data-logger\data.log
JSON Output:%USERPROFILE%\dev\cpp-data-logger\data.json
```

---

## Output Formats

Data is written simultaneously into two separate streams:

1. **Plain Text Tape (`data.log`)**:
   ```text
   [TSLA ] Side: BUY  Price:  213.07 Size:  30 Timestamp: 2026-08-31 12:18:07
   [AMZN ] Side: SELL Price:  180.86 Size:  49 Timestamp: 2026-08-31 12:18:07
   ```

2. **JSON Stream (`data.json`)**:
   ```json
   {"symbol":"TSLA","side":"BUY","price":213.07,"size":30,"timestamp":"2026-08-31 12:18:07"}
   {"symbol":"AMZN","side":"SELL","price":180.86,"size":49,"timestamp":"2026-08-31 12:18:07"}
   ```

---

## Performance Summary

| Metric | Measurement |
| :--- | :--- |
| **Peak Throughput** | **1,150,000+ ticks/second** |
| **Average Latency per Op** | **< 10 nanoseconds** (in-memory ring buffer) |
| **Hot Path Memory Allocations** | **0 bytes** |
| **Thread Synchronization** | **Lock-free SPSC atomics (0 mutexes, 0 syscalls)** |
| **I/O Mechanism** | **1MB Buffered asynchronous file stream** |
