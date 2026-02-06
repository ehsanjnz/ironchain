#include <chrono>
#include <iostream>
#include <memory>
#include <thread>

#include "ironchain/kernel.hpp"

namespace {

class MetricsModule final : public ironchain::Module {
public:
    void onInit() override {
        std::cout << "[metrics] initialized\n";
    }

    void onMessage(const ironchain::Message& msg) override {
        std::cout << "[metrics] received " << ironchain::toString(msg.type)
                  << " seq=" << msg.sequence
                  << " bytes=" << msg.payload.size()
                  << "\n";
    }

    void onShutdown() override {
        std::cout << "[metrics] shutdown\n";
    }
};

} // namespace

int main() {
    ironchain::Kernel kernel;

    auto registered = kernel.registerModule(1, std::make_unique<MetricsModule>());
    if (registered.isErr()) {
        std::cerr << "registerModule failed: " << registered.error() << "\n";
        return 1;
    }

    auto started = kernel.start();
    if (started.isErr()) {
        std::cerr << "start failed: " << started.error() << "\n";
        return 1;
    }

    ironchain::Message ping{
        .from = 1,
        .to = 1,
        .type = ironchain::MessageType::Ping,
        .payload = {0xAA, 0xBB},
        .priority = ironchain::MessagePriority::Normal,
        .sequence = 0,
    };

    auto posted = kernel.post(ping);
    if (posted.isErr()) {
        std::cerr << "post failed: " << posted.error() << "\n";
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    auto stopped = kernel.stop();
    if (stopped.isErr()) {
        std::cerr << "stop failed: " << stopped.error() << "\n";
        return 1;
    }

    return 0;
}
