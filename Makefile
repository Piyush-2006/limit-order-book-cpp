CXX = g++
CXXFLAGS = -O3 -std=c++20 -Wall -Wextra -pthread -Iinclude

all: demo test benchmark

demo: src/main.cpp include/types.hpp include/order.hpp include/limit_level.hpp include/memory_pool.hpp include/order_book.hpp
	$(CXX) $(CXXFLAGS) src/main.cpp -o demo

test: tests/test_order_book.cpp include/types.hpp include/order.hpp include/limit_level.hpp include/memory_pool.hpp include/order_book.hpp
	$(CXX) $(CXXFLAGS) tests/test_order_book.cpp -o test_suite
	./test_suite

benchmark: benchmarks/benchmark.cpp include/types.hpp include/order.hpp include/limit_level.hpp include/memory_pool.hpp include/order_book.hpp include/lockfree_queue.hpp
	$(CXX) $(CXXFLAGS) benchmarks/benchmark.cpp -o benchmark_runner

run-demo: demo
	./demo

run-benchmark: benchmark
	./benchmark_runner

clean:
	rm -f demo test_suite benchmark_runner
