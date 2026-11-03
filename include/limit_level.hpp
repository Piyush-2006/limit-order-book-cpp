#pragma once
#include "order.hpp"

// Represents a single price tier in the order book, managing a FIFO queue of resting orders
struct LimitLevel {
    Price price{0.0};
    Quantity total_volume{0};
    uint32_t order_count{0};
    Order* head{nullptr};
    Order* tail{nullptr};

    void append(Order* order) {
        order->next = nullptr;
        order->prev = tail;
        if (tail) {
            tail->next = order;
        } else {
            head = order;
        }
        tail = order;
        total_volume += order->quantity;
        order_count++;
    }

    void remove(Order* order) {
        if (!order) return;

        if (order->prev) {
            order->prev->next = order->next;
        } else {
            head = order->next;
        }

        if (order->next) {
            order->next->prev = order->prev;
        } else {
            tail = order->prev;
        }

        total_volume -= order->quantity;
        order_count--;
        order->prev = nullptr;
        order->next = nullptr;
    }

    [[nodiscard]] bool empty() const {
        return head == nullptr;
    }
};
