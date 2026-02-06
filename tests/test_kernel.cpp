#include <atomic>
#include <cstdint>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#include <chrono>

#include "ironchain/kernel.hpp"

namespace {

class RecorderModule final : public ironchain::Module {
public:
    void onInit() override {
        inited_.store(true);
    }

    void onMessage(const ironchain::Message& msg) override {
        std::scoped_lock lock(mutex_);
        receivedTypes_.push_back(static_cast<std::uint16_t>(msg.type));
    }

    void onShutdown() override {
        shut_.store(true);
    }

    [[nodiscard]] bool inited() const {
        return inited_.load();
    }

    [[nodiscard]] bool shut() const {
        return shut_.load();
    }

    [[nodiscard]] std::vector<std::uint16_t> receivedTypes() const {
        std::scoped_lock lock(mutex_);
        return receivedTypes_;
    }

private:
    mutable std::mutex mutex_;
    std::vector<std::uint16_t> receivedTypes_;
    std::atomic<bool> inited_{false};
    std::atomic<bool> shut_{false};
};

bool testKernelLifecycle() {
    ironchain::Kernel kernel;
    auto module = std::make_unique<RecorderModule>();
    auto* raw = module.get();

    if (kernel.registerModule(7, std::move(module)).isErr()) {
        std::cerr << "registerModule failed\n";
        return false;
    }

    if (kernel.start().isErr()) {
        std::cerr << "start failed\n";
        return false;
    }

    if (!raw->inited()) {
        std::cerr << "module onInit not called\n";
        return false;
    }

    ironchain::Message msg{
        .from = 7,
        .to = 7,
        .type = ironchain::MessageType::Ping,
        .payload = {1, 2, 3},
        .priority = ironchain::MessagePriority::Normal,
        .sequence = 0,
    };

    if (kernel.post(msg).isErr()) {
        std::cerr << "post failed\n";
        return false;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    if (kernel.stop().isErr()) {
        std::cerr << "stop failed\n";
        return false;
    }

    if (!raw->shut()) {
        std::cerr << "module onShutdown not called\n";
        return false;
    }

    auto received = raw->receivedTypes();
    if (received.size() != 1 || received[0] != static_cast<std::uint16_t>(ironchain::MessageType::Ping)) {
        std::cerr << "unexpected message routing result\n";
        return false;
    }

    return true;
}

bool testPriorityOrdering() {
    ironchain::Kernel kernel;
    auto module = std::make_unique<RecorderModule>();
    auto* raw = module.get();

    if (kernel.registerModule(1, std::move(module)).isErr()) {
        return false;
    }

    if (kernel.start().isErr()) {
        return false;
    }

    ironchain::Message low{
        .from = 1,
        .to = 1,
        .type = ironchain::MessageType::Tx,
        .payload = {},
        .priority = ironchain::MessagePriority::Low,
        .sequence = 100,
    };

    ironchain::Message high{
        .from = 1,
        .to = 1,
        .type = ironchain::MessageType::Block,
        .payload = {},
        .priority = ironchain::MessagePriority::High,
        .sequence = 101,
    };

    if (kernel.post(low).isErr()) {
        return false;
    }

    if (kernel.post(high).isErr()) {
        return false;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    if (kernel.stop().isErr()) {
        return false;
    }

    auto received = raw->receivedTypes();
    if (received.size() != 2) {
        return false;
    }

    return received[0] == static_cast<std::uint16_t>(ironchain::MessageType::Block) &&
           received[1] == static_cast<std::uint16_t>(ironchain::MessageType::Tx);
}

} // namespace

int main() {
    if (!testKernelLifecycle()) {
        return 1;
    }

    if (!testPriorityOrdering()) {
        return 1;
    }

    std::cout << "all kernel tests passed\n";
    return 0;
}
