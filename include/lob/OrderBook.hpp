#ifndef VANGUARDCLOB_ORDERBOOK_HPP
#define VANGUARDCLOB_ORDERBOOK_HPP

#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
#include <vector>

#include <optional>

#include "types.hpp"

namespace lob{

    class OrderBook{

        private:
        
            std::map<int64_t, std::list<Order>,std::greater<int64_t>> bids;
            std::map<int64_t,std::list<Order>> asks;
            std::unordered_map<int64_t,std::list<Order>::iterator> lookup;
        
        public:
            OrderBook() = default;
            
            std::vector<Trade> add_order(const Order& order);
            std::vector<Trade> modifyOrder(int64_t orderId, int32_t
                newQuantity, int64_t newPriceTicks, int64_t timestampNs);
            
            bool cancelOrder(int64_t orderId);

            std::optional<int64_t> bestBid() const;
            std::optional<int64_t> betAsk() const;
    };
}
#endif