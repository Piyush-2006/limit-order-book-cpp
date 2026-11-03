#pragma once
#include "order.hpp"
#include <vector>
#include <cstddef>

// Pre-allocated contiguous memory pool for Order objects to eliminate malloc/free in hot path
class OrderMemoryPool {
private:
    std::vector<Order> pool;
    std::vector<Order*> free_list;
    size_t capacity;

public:
    explicit OrderMemoryPool(size_t max_orders = 500000) : capacity(max_orders) {
        pool.resize(capacity);
        free_list.reserve(capacity);
        for (size_t i = 0; i < capacity; ++i) {
            free_list.push_back(&pool[i]);
        }
    }

    Order* allocate() {
        if (free_list.empty()) {
            return new Order();
        }
        Order* order = free_list.back();
        free_list.pop_back();
        order->reset();
        return order;
    }

    void deallocate(Order* order) {
        if (!order) return;
        if (order >= &pool.front() && order <= &pool.back()) {
            order->reset();
            free_list.push_back(order);
        } else {
            delete order;
        }
    }

    [[nodiscard]] size_t available() const {
        return free_list.size();
    }
};
