#pragma once
#include <atomic>
#include <vector>
#include <cstddef>

template<typename T, size_t Capacity = 65536>
class LockFreeQueue {
    static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be a power of 2");
    
private:
    alignas(64) std::atomic<size_t> tail{0};
    char pad1[64 - sizeof(std::atomic<size_t>)];

    alignas(64) std::atomic<size_t> head{0};
    char pad2[64 - sizeof(std::atomic<size_t>)];

    std::vector<T> buffer;
    static constexpr size_t mask = Capacity - 1;

public:
    LockFreeQueue() : buffer(Capacity) {}

    bool push(const T& item) {
        const size_t current_tail = tail.load(std::memory_order_relaxed);
        const size_t current_head = head.load(std::memory_order_acquire);

        if ((current_tail - current_head) >= Capacity) {
            return false;
        }

        buffer[current_tail & mask] = item;
        tail.store(current_tail + 1, std::memory_order_release);
        return true;
    }

    bool pop(T& item) {
        const size_t current_head = head.load(std::memory_order_relaxed);
        const size_t current_tail = tail.load(std::memory_order_acquire);

        if (current_head == current_tail) {
            return false;
        }

        item = buffer[current_head & mask];
        head.store(current_head + 1, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool empty() const {
        return head.load(std::memory_order_relaxed) == tail.load(std::memory_order_relaxed);
    }
};
