#include "ironchain/kernel.hpp"

#include <chrono>
#include <vector>

namespace ironchain {

Kernel::Kernel(KernelConfig config)
    : config_(config),
      running_(false),
      nextSequence_(1) {
}

Kernel::~Kernel() {
    (void)stop();
}

Result<void> Kernel::registerModule(ModuleID id, std::unique_ptr<Module> module) {
    if (!module) {
        return Result<void>::err("module is null");
    }

    std::scoped_lock lock(mutex_);
    if (modules_.contains(id)) {
        return Result<void>::err("module id already registered");
    }

    modules_.emplace(id, std::move(module));
    return Result<void>::ok();
}

Result<void> Kernel::post(Message message) {
    std::scoped_lock lock(mutex_);

    if (queue_.size() >= config_.maxQueueDepth) {
        return Result<void>::err("message queue full");
    }

    if (message.sequence == 0) {
        message.sequence = nextSequence_.fetch_add(1);
    }

    queue_.push(QueueItem{std::move(message)});
    cv_.notify_all();
    return Result<void>::ok();
}

Result<void> Kernel::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) {
        return Result<void>::err("kernel already running");
    }

    std::vector<Module*> initOrder;
    {
        std::scoped_lock lock(mutex_);
        initOrder.reserve(modules_.size());
        for (auto& [_, module] : modules_) {
            initOrder.push_back(module.get());
        }
    }

    for (auto* module : initOrder) {
        module->onInit();
    }

    mainLoopThread_ = std::thread([this]() { runMainLoop(); });
    worker1Thread_ = std::thread([this]() { runWorkerLoop(); });
    worker2Thread_ = std::thread([this]() { runWorkerLoop(); });

    return Result<void>::ok();
}

Result<void> Kernel::stop() {
    bool expected = true;
    if (!running_.compare_exchange_strong(expected, false)) {
        return Result<void>::ok();
    }

    cv_.notify_all();

    if (mainLoopThread_.joinable()) {
        mainLoopThread_.join();
    }
    if (worker1Thread_.joinable()) {
        worker1Thread_.join();
    }
    if (worker2Thread_.joinable()) {
        worker2Thread_.join();
    }

    std::vector<Module*> shutdownOrder;
    {
        std::scoped_lock lock(mutex_);
        shutdownOrder.reserve(modules_.size());
        for (auto& [_, module] : modules_) {
            shutdownOrder.push_back(module.get());
        }
    }

    for (auto* module : shutdownOrder) {
        module->onShutdown();
    }

    return Result<void>::ok();
}

bool Kernel::isRunning() const {
    return running_.load();
}

std::size_t Kernel::queueDepth() const {
    std::scoped_lock lock(mutex_);
    return queue_.size();
}

void Kernel::runMainLoop() {
    while (running_.load()) {
        auto message = dequeueForDispatch();
        if (!message.has_value()) {
            continue;
        }

        Module* target = nullptr;
        {
            std::scoped_lock lock(mutex_);
            auto iter = modules_.find(message->to);
            if (iter == modules_.end()) {
                continue;
            }
            target = iter->second.get();
        }

        target->onMessage(*message);
    }
}

void Kernel::runWorkerLoop() {
    while (running_.load()) {
        std::unique_lock lock(mutex_);
        cv_.wait_for(lock, std::chrono::milliseconds(10), [this]() {
            return !running_.load();
        });
    }
}

std::optional<Message> Kernel::dequeueForDispatch() {
    std::unique_lock lock(mutex_);
    cv_.wait(lock, [this]() {
        return !running_.load() || !queue_.empty();
    });

    if (queue_.empty()) {
        return std::nullopt;
    }

    auto item = queue_.top();
    queue_.pop();
    return item.message;
}

} // namespace ironchain
