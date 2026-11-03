#include "order_book.hpp"
#include <iostream>

int main() {
    std::cout << "==================================================================\n";
    std::cout << "    Ultra-Low Latency Limit Order Book (LOB) Demonstration Engine \n";
    std::cout << "==================================================================\n";

    LimitOrderBook lob;

    std::cout << "\n[Step 1] Seeding market depth with resting Bid and Ask orders...\n";
    lob.add_limit_order(1, Side::BUY, 100.00, 50);
    lob.add_limit_order(2, Side::BUY, 99.75, 120);
    lob.add_limit_order(3, Side::BUY, 99.50, 200);

    lob.add_limit_order(4, Side::SELL, 100.25, 40);
    lob.add_limit_order(5, Side::SELL, 100.50, 150);
    lob.add_limit_order(6, Side::SELL, 100.75, 300);

    lob.print_depth(5);

    std::cout << "[Step 2] Incoming aggressive BUY order (Taker #7: 70 units @ $100.50)...\n";
    std::cout << "         Crosses the spread: should match all 40 units @ $100.25,\n";
    std::cout << "         and 30 units @ $100.50 (leaving 120 units resting @ $100.50).\n\n";

    auto trades = lob.add_limit_order(7, Side::BUY, 100.50, 70);
    for (const auto& trade : trades) {
        trade.print();
    }

    lob.print_depth(5);

    std::cout << "[Step 3] Cancelling resting order #2 (120 units @ $99.75)...\n";
    bool canceled = lob.cancel_order(2);
    std::cout << "         Cancellation status: " << (canceled ? "SUCCESS (O(1) lookup)" : "FAILED") << "\n";

    lob.print_depth(5);

    std::cout << "[Step 4] Incoming aggressive SELL order (Taker #8: 60 units @ $99.00)...\n";
    std::cout << "         Crosses the spread: should match all 50 units @ $100.00,\n";
    std::cout << "         and 10 units @ $99.50 (leaving 190 units resting @ $99.50).\n\n";

    trades = lob.add_limit_order(8, Side::SELL, 99.00, 60);
    for (const auto& trade : trades) {
        trade.print();
    }

    lob.print_depth(5);

    std::cout << "Demonstration complete. Run 'make benchmark' for latency testing.\n";
    return 0;
}
