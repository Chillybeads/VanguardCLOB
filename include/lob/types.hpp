#ifndef VANGUARDCLOB_TYPE_HPP
#define VANGUARDCLOB_TYPE_HPP

#include <cstdint>

namespace lob {

    enum class Side {BID, ASK};
    enum class EventType {ADD, MODIFY, CANCEL};

    struct Order{
        
        int64_t orderId;
        int64_t timestampNs;
        int64_t priceTicks;

        int32_t quantity;
        Side side;
    };
    struct Trade {
        int64_t timestampNs;
        int64_t makerOrderId;
        int64_t takerOrderId;
        int64_t priceTicks;

        int32_t quantity;
    };
}
#endif