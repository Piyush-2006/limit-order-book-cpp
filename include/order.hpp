#pragma once
#include "types.hpp"

// Intrusive node: Order struct embeds prev/next pointers directly to eliminate heap node wrappers
struct Order {
    OrderId id{0};
    Side side{Side::BUY};
    Price price{0.0};
    Quantity quantity{0};
    Quantity initial_quantity{0};
    Timestamp timestamp{};

    // Intrusive pointers for O(1) doubly linked list operations inside LimitLevel
    Order* prev{nullptr};
    Order* next{nullptr};

    void reset() {
        id = 0;
        side = Side::BUY;
        price = 0.0;
        quantity = 0;
        initial_quantity = 0;
        prev = nullptr;
        next = nullptr;
    }
};
