# Ultra-Low Latency Limit Order Book & Matching Engine


A high-frequency, in-memory limit order book (LOB) and continuous matching engine built in **Modern C++ (C++20)**. Engineered for sub-microsecond tick-to-trade latency, deterministic Price-Time Priority (FIFO) execution, and zero dynamic memory allocations on the critical trading path.

## Quickstart

```bash
# 1. Run unit tests
make -f Makefile test

# 2. Run interactive market depth demonstration
make -f Makefile run-demo

# 3. Run 100,000 order benchmark
make -f Makefile run-benchmark
```
