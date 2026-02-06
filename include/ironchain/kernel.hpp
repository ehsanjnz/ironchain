#pragma once

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <unordered_map>

#include "ironchain/message.hpp"
#include "ironchain/module.hpp"
#include "ironchain/result.hpp"

namespace ironchain {

struct KernelConfig {
    std::size_t maxQueueDepth = 10000;
};

class Kernel {
public:
    explicit Kernel(KernelConfig config = {});
    ~Kernel();

    Kernel(const Kernel&) = delete;
    Kernel& operator=(const Kernel&) = delete;

    Result<void> registerModule(ModuleID id, std::unique_ptr<Module> module);
    Result<void> post(Message message);

    Result<void> start();
    Result<void> stop();

    [[nodiscard]] bool isRunning() const;
    [[nodiscard]] std::size_t queueDepth() const;

private:
    struct QueueItem {
        Message message;
    };

    struct QueueItemComparator {
        bool operator()(const QueueItem& lhs, const QueueItem& rhs) const {
            if (lhs.message.priority != rhs.message.priority) {
                return static_cast<std::uint8_t>(lhs.message.priority) >
                       static_cast<std::uint8_t>(rhs.message.priority);
            }

            return lhs.message.sequence > rhs.message.sequence;
        }
    };

    void runMainLoop();
    void runWorkerLoop();
    std::optional<Message> dequeueForDispatch();

    KernelConfig config_;
    std::unordered_map<ModuleID, std::unique_ptr<Module>> modules_;

    std::atomic<bool> running_;
    std::atomic<std::uint64_t> nextSequence_;

    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::priority_queue<QueueItem, std::vector<QueueItem>, QueueItemComparator> queue_;

    std::thread mainLoopThread_;
    std::thread worker1Thread_;
    std::thread worker2Thread_;
};

} // namespace ironchain
