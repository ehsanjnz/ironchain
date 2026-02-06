#pragma once

#include <cstdint>

#include "ironchain/types.hpp"

namespace ironchain {

struct Message {
    ModuleID from;
    ModuleID to;
    MessageType type;
    ByteBuffer payload;
    MessagePriority priority;
    std::uint64_t sequence;
};

} // namespace ironchain
