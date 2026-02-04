# Kernel & Message Bus

## Kernel Responsibilities

The kernel is the only component allowed to orchestrate side effects. It provides the deterministic event loop, message router, task scheduler, plugin loader, and thread isolation.

**Thread model (solo edition):**

- MainLoop thread
- Worker1 thread
- Worker2 thread

All modules must communicate exclusively via the kernel message bus.

## Module Interface

```cpp
class Module {
public:
    virtual void onInit() = 0;
    virtual void onMessage(const Message& msg) = 0;
    virtual void onShutdown() = 0;
    virtual ~Module() = default;
};
```

## Message Bus

### Message Format

```cpp
struct Message {
    ModuleID from;
    ModuleID to;
    MessageType type;
    ByteBuffer payload;
};
```

### Rules

- Direct module-to-module calls are forbidden.
- The kernel owns message routing, queueing, and scheduling.
- Message ordering must be deterministic.
- Message serialization is deterministic and byte-identical across platforms.

## Scheduling Guarantees

The scheduler provides:

- Deterministic ordering based on message timestamps and module priority
- Backpressure controls to prevent unbounded queues
- Strict isolation between modules to prevent shared mutable state

## Crash Safety & Replay

- Each module defines a checkpoint policy and deterministic recovery path.
- The kernel restarts modules with replayed message sequences.
- All restart paths are side-effect free outside the kernel.

## Plugin Loading

- Modules are loaded as plugins with explicit versioned interfaces.
- Plugin initialization must be deterministic and idempotent.
- Any plugin mismatch is treated as a fatal error at startup.
