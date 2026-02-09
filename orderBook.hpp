#include <map>
#include <deque>
#include "Order.hpp"

enum class side {
    Buy = 1,
    Sell = 0
};


class OrderBook {
private:
    struct askPriceComparator
    {
        /* This functor will never throw an error, 
        so we can omit the safety code using noexcept*/
        bool operator()(const int lhs, const int rhs) const noexcept{
            return lhs < rhs;
        }
    };
    
    struct bidPriceComparator
    {
        /* same as written above */
        bool operator()(const int lhs, const int rhs) const noexcept{
            return lhs > rhs;
        }
    };

    std::map<int, std::deque<Order>, bidPriceComparator> bidPrices;
    std::map<int, std::deque<Order>, askPriceComparator> askPrices;
    long long totalVolumExecuted = 0;
public:
    /* This function is not going to throw any errors that will 
    be fatal for the system, hence we can wrap it using noexcept as well*/
    void getAndExecuteOrder(Order&& newOrder) noexcept{
        if (newOrder.type == side::Buy) {
            while (
                !askPrices.empty() &&
                newOrder.price >= askPrices.begin()->first &&
                newOrder.volume
            ) {
                auto it = askPrices.begin();
                auto& currentLevel = it->second;
                auto& orders = currentLevel.front();
                if (newOrder.volume >= orders.volume) [[unlikely]] {
                    newOrder.volume -= orders.volume;
                    totalVolumExecuted += orders.volume;
                    currentLevel.pop_front();
                    if (currentLevel.empty()) {
                        askPrices.erase(it);
                    }
                } else [[likely]] {
                    orders.volume -= newOrder.volume;
                    totalVolumExecuted += newOrder.volume;
                    newOrder.volume = 0;
                }
            }
            if (newOrder.volume)
                bidPrices[newOrder.price].push_back(newOrder);
        } else {
            while (
                !bidPrices.empty() &&
                newOrder.price <= bidPrices.begin()->first &&
                newOrder.volume
            ) {
                auto it = bidPrices.begin();
                auto& currentLevel = it->second;
                auto& orders = currentLevel.front();
                if (newOrder.volume >= orders.volume) [[unlikely]]{
                    newOrder.volume -= orders.volume;
                    totalVolumExecuted += orders.volume;
                    currentLevel.pop_front();
                    if (currentLevel.empty()) {
                        bidPrices.erase(it);
                    }
                } else [[likely]] {
                    orders.volume -= newOrder.volume;
                    totalVolumExecuted += newOrder.volume;
                    newOrder.volume = 0;
                }
            }
            if (newOrder.volume)
                askPrices[newOrder.price].push_back(newOrder);
        }
    }

    void getTotalVolumeExecuted() {
        std::cout << "Total Volume Executed: " << totalVolumExecuted << std::endl;
    }
};
