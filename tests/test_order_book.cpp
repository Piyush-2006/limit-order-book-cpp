#include "../include/order_book.hpp"
#include <cassert>
#include <iostream>

void test_insert_and_depth() {
    LimitOrderBook lob;
    lob.add_limit_order(1, Side::BUY, 100.0, 50);
    lob.add_limit_order(2, Side::BUY, 99.5, 30);
    lob.add_limit_order(3, Side::SELL, 101.0, 40);
    lob.add_limit_order(4, Side::SELL, 101.5, 60);

    const auto [best_bid, bid_vol] = lob.get_best_bid();
    const auto [best_ask, ask_vol] = lob.get_best_ask();

    assert(best_bid == 100.0);
    assert(bid_vol == 50);
    assert(best_ask == 101.0);
    assert(ask_vol == 40);
    assert(lob.get_spread() == 1.0);
    assert(lob.active_order_count() == 4);

    std::cout << "[PASS] test_insert_and_depth passed successfully.\n";
}

void test_fifo_priority() {
    LimitOrderBook lob;
    lob.add_limit_order(10, Side::BUY, 100.0, 20);
    lob.add_limit_order(11, Side::BUY, 100.0, 30);

    auto trades = lob.add_limit_order(12, Side::SELL, 100.0, 25);

    assert(trades.size() == 2);
    assert(trades[0].maker_order_id == 10);
    assert(trades[0].quantity == 20);
    assert(trades[1].maker_order_id == 11);
    assert(trades[1].quantity == 5);

    const auto [best_bid, bid_vol] = lob.get_best_bid();
    assert(best_bid == 100.0);
    assert(bid_vol == 25);
    assert(lob.active_order_count() == 1);

    std::cout << "[PASS] test_fifo_priority passed successfully.\n";
}

void test_cancellation() {
    LimitOrderBook lob;
    lob.add_limit_order(20, Side::BUY, 95.0, 100);
    lob.add_limit_order(21, Side::BUY, 96.0, 50);

    assert(lob.get_best_bid().first == 96.0);
    assert(lob.active_order_count() == 2);

    bool ok = lob.cancel_order(21);
    assert(ok == true);
    assert(lob.active_order_count() == 1);
    assert(lob.get_best_bid().first == 95.0);

    bool fake = lob.cancel_order(999);
    assert(fake == false);

    std::cout << "[PASS] test_cancellation passed successfully.\n";
}

int main() {
    std::cout << "Running LimitOrderBook Unit Test Suite...\n\n";
    test_insert_and_depth();
    test_fifo_priority();
    test_cancellation();
    std::cout << "\nALL UNIT TESTS PASSED (100% Correctness Verified).\n";
    return 0;
}
