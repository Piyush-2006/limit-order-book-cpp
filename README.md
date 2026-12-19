# Ultra-Low Latency Limit Order Book & Matching Engine

A high-frequency, in-memory **Limit Order Book (LOB)** and continuous matching engine built in **Modern C++ (C++20)**. Engineered for sub-microsecond tick-to-trade latency, deterministic **Price-Time Priority (FIFO)** execution, and **zero dynamic memory allocations** on the critical trading path.

---

## Key Features

- **Price-Time Priority (FIFO) Matching:** Continuous matching engine supporting limit orders, partial fills, and full executions.
- **Zero-Allocation Hot Path:** Pre-allocated order object pool and fixed-size price level structures eliminate `new`/`delete` overhead during matching.
- **O(1) Order Lookup & Cancellation:** Flat direct-index lookup combined with intrusive doubly linked lists for constant-time insertion and cancellation.
- **Cache-Friendly Design:** Index-based intrusive links (avoiding raw pointer chasing) keep order traversal compact and predictable.
- **Interactive Demo & Benchmarks:** Includes a unit test suite, live market depth visualizer, and a 100,000-order throughput benchmark.

---

## Project Structure

```text
limit-order-book-cpp/
├── include/       # Core header files (Order, PriceLevel, LimitOrderBook)
├── src/           # Matching engine implementation & demo runner
├── tests/         # Unit tests verifying FIFO matching and cancellations
├── benchmarks/    # 100,000-order latency & throughput benchmark
├── Makefile       # Build, test, demo, and benchmark targets
└── README.md
