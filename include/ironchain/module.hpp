#pragma once

#include "ironchain/message.hpp"

namespace ironchain {

class Module {
public:
    virtual void onInit() = 0;
    virtual void onMessage(const Message& msg) = 0;
    virtual void onShutdown() = 0;
    virtual ~Module() = default;
};

} // namespace ironchain
