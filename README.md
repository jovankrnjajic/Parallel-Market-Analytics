# Parallel Market Analytics

High-performance C++20 stock market analytics engine using:

- memory-mapped files (`mmap`)
- binary market data storage
- parallel workload scheduling
- `std::async` and `std::future`
- cache-friendly contiguous data layout

The project processes historical S&P 500 market data downloaded with Python and performs parallel analytics on per-ticker data blocks.

---

# Features

- Binary market data pipeline
- Memory-mapped file access
- Parallel metrics computation
- Greedy workload balancing across CPU threads
- Console interface for querying metrics
- Persistent metrics cache (`results.txt`)

---

# Metrics

The engine computes:

- All-Time High / Low
- Maximum Daily Volatility
- Total Shares Volume
- Total Dollar Volume
- Average Daily Volume
- Simple Moving Average (SMA)
- Longest Bull Run

---

# Project Structure

```text
include/
│
├── analytics.hpp
├── loader.hpp
├── pipeline.hpp
├── structs.hpp
└── ui.hpp

src/
│
├── analytics.cpp
├── loader.cpp
├── pipeline.cpp
└── main.cpp

scripts/
│
└── download_data.py

data/
│
├── stocks.bin
└── ticker_ids.csv
```

---

# Building

Requirements:

- C++20 compiler
- CMake 3.15+
- Linux (uses `mmap`)

Build:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

---

# Running

```bash
cd build

./trading_analytics \
    ../data/stocks.bin \
    ../data/ticker_ids.csv
```

---

# Data Pipeline

Market data is downloaded using Python and `yfinance`.

The Python script:

1. Downloads S&P 500 historical daily data
2. Converts ticker symbols
3. Serializes records into compact binary format
4. Generates ticker metadata mapping

Binary format used by the C++ engine:

```cpp
struct StockDay
{
    uint16_t ticker_id;

    uint32_t date;

    float open;
    float high;
    float low;
    float close;

    uint64_t volume;
};
```

---

# Parallel Processing Design

The engine:

1. Memory-maps the binary dataset
2. Builds contiguous ticker blocks
3. Sorts workloads by block size
4. Greedily distributes work across threads
5. Executes analytics using `std::async`

This avoids:
- shared writes
- mutex contention
- unnecessary memory copies

---

# Notes

The dataset included during development is intentionally moderate in size (~83 MB) to allow rapid iteration and debugging while preserving an architecture suitable for significantly larger datasets.

---
