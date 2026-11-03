#pragma once
#include "types.hpp"
#include "order.hpp"
#include "limit_level.hpp"
#include "memory_pool.hpp"
#include <map>
#include <unordered_map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <algorithm>

class LimitOrderBook {
private:
    std::map<Price, LimitLevel, std::greater<Price>> bids;
    std::map<Price, LimitLevel, std::less<Price>> asks;
    std::unordered_map<OrderId, Order*> order_map;
    OrderMemoryPool pool;

public:
    explicit LimitOrderBook(size_t max_orders = 500000) : pool(max_orders) {}

    std::vector<Trade> add_limit_order(OrderId id, Side side, Price price, Quantity qty) {
        std::vector<Trade> trades;
        trades.reserve(8);
        Quantity remaining = qty;
        const auto now = std::chrono::high_resolution_clock::now();

        if (side == Side::BUY) {
            auto ask_it = asks.begin();
            while (ask_it != asks.end() && ask_it->first <= price && remaining > 0) {
                LimitLevel& level = ask_it->second;
                Order* current = level.head;

                while (current && remaining > 0) {
                    Order* next_order = current->next;
                    Quantity match_qty = std::min(remaining, current->quantity);

                    trades.push_back(Trade{current->id, id, current->price, match_qty, now});

                    remaining -= match_qty;
                    current->quantity -= match_qty;
                    level.total_volume -= match_qty;

                    if (current->quantity == 0) {
                        order_map.erase(current->id);
                        level.remove(current);
                        pool.deallocate(current);
                    }
                    current = next_order;
                }

                if (level.empty()) {
                    ask_it = asks.erase(ask_it);
                } else {
                    ++ask_it;
                }
            }

            if (remaining > 0) {
                Order* resting = pool.allocate();
                resting->id = id;
                resting->side = side;
                resting->price = price;
                resting->quantity = remaining;
                resting->initial_quantity = qty;
                resting->timestamp = now;

                bids[price].price = price;
                bids[price].append(resting);
                order_map[id] = resting;
            }
        } else {
            auto bid_it = bids.begin();
            while (bid_it != bids.end() && bid_it->first >= price && remaining > 0) {
                LimitLevel& level = bid_it->second;
                Order* current = level.head;

                while (current && remaining > 0) {
                    Order* next_order = current->next;
                    Quantity match_qty = std::min(remaining, current->quantity);

                    trades.push_back(Trade{current->id, id, current->price, match_qty, now});

                    remaining -= match_qty;
                    current->quantity -= match_qty;
                    level.total_volume -= match_qty;

                    if (current->quantity == 0) {
                        order_map.erase(current->id);
                        level.remove(current);
                        pool.deallocate(current);
                    }
                    current = next_order;
                }

                if (level.empty()) {
                    bid_it = bids.erase(bid_it);
                } else {
                    ++bid_it;
                }
            }

            if (remaining > 0) {
                Order* resting = pool.allocate();
                resting->id = id;
                resting->side = side;
                resting->price = price;
                resting->quantity = remaining;
                resting->initial_quantity = qty;
                resting->timestamp = now;

                asks[price].price = price;
                asks[price].append(resting);
                order_map[id] = resting;
            }
        }

        return trades;
    }

    bool cancel_order(OrderId id) {
        auto it = order_map.find(id);
        if (it == order_map.end()) {
            return false;
        }

        Order* order = it->second;
        Price price = order->price;

        if (order->side == Side::BUY) {
            auto level_it = bids.find(price);
            if (level_it != bids.end()) {
                level_it->second.remove(order);
                if (level_it->second.empty()) {
                    bids.erase(level_it);
                }
            }
        } else {
            auto level_it = asks.find(price);
            if (level_it != asks.end()) {
                level_it->second.remove(order);
                if (level_it->second.empty()) {
                    asks.erase(level_it);
                }
            }
        }

        order_map.erase(it);
        pool.deallocate(order);
        return true;
    }

    [[nodiscard]] std::pair<Price, Quantity> get_best_bid() const {
        if (bids.empty()) return {0.0, 0};
        const auto& [price, level] = *bids.begin();
        return {price, level.total_volume};
    }

    [[nodiscard]] std::pair<Price, Quantity> get_best_ask() const {
        if (asks.empty()) return {0.0, 0};
        const auto& [price, level] = *asks.begin();
        return {price, level.total_volume};
    }

    [[nodiscard]] double get_spread() const {
        if (bids.empty() || asks.empty()) return 0.0;
        return asks.begin()->first - bids.begin()->first;
    }

    [[nodiscard]] size_t active_order_count() const {
        return order_map.size();
    }

    void print_depth(size_t levels = 5) const {
        std::cout << "\n================= MARKET DEPTH (L2) =================\n";
        std::cout << "  TYPE    |   PRICE   |  VOLUME  |  ORDERS \n";
        std::cout << "-----------------------------------------------------\n";

        std::vector<std::pair<Price, LimitLevel>> ask_snapshot;
        size_t count = 0;
        for (const auto& kv : asks) {
            if (count++ >= levels) break;
            ask_snapshot.push_back(kv);
        }
        std::reverse(ask_snapshot.begin(), ask_snapshot.end());
        for (const auto& [price, lvl] : ask_snapshot) {
            std::cout << "  ASK     |  $" << std::fixed << std::setprecision(2) << std::setw(6) << price
                      << "  |  " << std::setw(6) << lvl.total_volume
                      << "  |  " << std::setw(4) << lvl.order_count << "\n";
        }

        std::cout << "-----------------------------------------------------\n";
        if (!bids.empty() && !asks.empty()) {
            std::cout << "  SPREAD  |  $" << std::fixed << std::setprecision(2)
                      << (asks.begin()->first - bids.begin()->first) << "\n";
        } else {
            std::cout << "  SPREAD  |  N/A\n";
        }
        std::cout << "-----------------------------------------------------\n";

        count = 0;
        for (const auto& [price, lvl] : bids) {
            if (count++ >= levels) break;
            std::cout << "  BID     |  $" << std::fixed << std::setprecision(2) << std::setw(6) << price
                      << "  |  " << std::setw(6) << lvl.total_volume
                      << "  |  " << std::setw(4) << lvl.order_count << "\n";
        }
        std::cout << "=====================================================\n\n";
    }
};
