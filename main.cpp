#include <random>
#include <iostream>
#include <vector>
#include <chrono>
#include "orderBook.hpp"

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> priceDist(-5'000, 5'000);
    std::uniform_int_distribution<> sideDist(0, 1);
    std::uniform_int_distribution<> volDist(1, 100);
    std::uniform_int_distribution<> iD(1, 1'000'000);
    int numops = 1'001'000;
    int basePrice = 15'000;
    std::vector<Order> myOrder;
    OrderBook myBook;
    // warmer section for the cache:

    myOrder.resize(numops);
    for (int i = 0; i < numops; i++) {
        Order currOrder{
            iD(gen), 
            basePrice+priceDist(gen), 
            0, 
            volDist(gen), 
            static_cast<side>(sideDist(gen))
        };
        myOrder[i] = currOrder;
    }

    for (int i = 0; i < 1'000; i++) {
        myBook.getAndExecuteOrder(std::move(myOrder[i]));
    }

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 1'000; i < numops; i++) {
        myBook.getAndExecuteOrder(std::move(myOrder[i]));
    }
    auto end = std::chrono::high_resolution_clock::now();

    auto duration = std::chrono::duration_cast<
                        std::chrono::nanoseconds
                    >(end - start);
    long long time = duration.count();

    double total_ms = time / 1'000'000.0;
    double avg_ns = static_cast<double>(time) / numops;

    std::cout << "--- Benchmark Results ---" << std::endl;
    myBook.getTotalVolumeExecuted();
    std::cout << "Total Time: " << total_ms << " ms" << std::endl;
    std::cout << "Avg Latency: " << avg_ns << " ns/order" << std::endl;
}