#pragma once
#include <cstdint>
#include <chrono>
#include <string>
#include <iostream>

using OrderId = uint64_t;
using Price = double;
using Quantity = uint32_t;
using Timestamp = std::chrono::high_resolution_clock::time_point;

enum class Side : uint8_t {
    BUY = 0,
    SELL = 1
};

enum class OrderType : uint8_t {
    LIMIT = 0,
    MARKET = 1
};

inline const char* to_string(Side side) {
    return side == Side::BUY ? "BUY" : "SELL";
}

struct Trade {
    OrderId maker_order_id;
    OrderId taker_order_id;
    Price price;
    Quantity quantity;
    Timestamp timestamp;

    void print() const {
        std::cout << "[TRADE EXECUTION] Maker: #" << maker_order_id
                  << " | Taker: #" << taker_order_id
                  << " | Price: $" << price
                  << " | Quantity: " << quantity << " units\n";
    }
};
