# Kernel, Message Bus, and Network Contract

## 1. Kernel Responsibilities

The kernel is the deterministic control plane for a node process. It owns:

- Event loop
- Message routing
- Task scheduling
- Plugin loading and lifecycle management
- Thread isolation boundaries

No module may perform out-of-band coordination that bypasses kernel mediation.

## 2. Thread Model (Solo Edition)

- `MainLoop` thread
- `Worker1` thread
- `Worker2` thread

Deterministic scheduling requirements:

- Work assignment is derived from deterministic routing rules.
- Cross-thread communication occurs only via kernel-managed queues.
- Queue ordering and dequeue policy are deterministic and versioned.

## 3. Module Interface Contract

```cpp
class Module {
public:
    virtual void onInit() = 0;
    virtual void onMessage(const Message& msg) = 0;
    virtual void onShutdown() = 0;
    virtual ~Module() = default;
};
```

Module invariants:

- `onInit()` is idempotent under deterministic restart.
- `onMessage()` is pure relative to input + module state and only emits side effects through returned/posted messages.
- `onShutdown()` flushes deterministic checkpoint state only.

## 4. Message Bus Contract

### Message Format

```cpp
struct Message {
    ModuleID from;
    ModuleID to;
    MessageType type;
    ByteBuffer payload;
};
```

### Bus Rules

- Direct module-to-module calls are prohibited.
- Kernel is exclusive owner of message queues and dispatch.
- Ordering must be deterministic for equal input logs.
- Payload encoding/decoding is canonical and byte-stable.
- Routing failures are explicit and deterministic (no silent drop).

## 5. Scheduler Requirements

- Deterministic run ordering (stable priority + sequence index).
- Bounded queue depth and backpressure strategy.
- Starvation prevention via deterministic fairness policy.
- Replay mode executes identical dispatch order as live mode.

## 6. Crash Safety and Replay

- Modules define checkpoint epochs and deterministic restore handlers.
- Kernel replays persisted message logs to recover state.
- Recovery path emits deterministic diagnostics and terminates on irrecoverable mismatch.
- Restart is idempotent: repeated recovery yields identical post-recovery state.

## 7. Plugin Loading

- Plugins use explicit versioned ABI/API contracts.
- Startup validates compatibility matrix before activation.
- Initialization order is deterministic.
- Plugin mismatch or contract violations fail-fast at startup.

## 8. Network Wire Protocol

Frame format:

```text
[magic][version][type][length][payload][crc32]
```

Message types:

- Handshake
- PeerList
- Block
- Tx
- BlockRequest
- BlockResponse
- StateRequest
- StateResponse
- Ping / Pong
- ConsensusVote
- SlashProof

Validation requirements:

- Strict bounds checks on length and payload schema.
- CRC32 verification before decode.
- Deterministic rejection path for malformed frames.
- Version negotiation is explicit and replay-safe.

## 9. Gossip Dissemination Rules

- Max peers: 50
- TTL: 3 hops
- Broadcast fanout: 8 peers

Operational constraints:

- Peer selection algorithm must be deterministic under identical peer table snapshots.
- Duplicate suppression and seen-set expiration must not depend on wall-clock nondeterminism.
- Gossip backpressure must preserve liveness while maintaining queue bounds.

## 10. Security and Isolation Boundaries

- No global mutable state.
- No shared writable state across modules without message serialization boundary.
- No hidden side effects outside kernel-owned facilities.
- No exception-based control flow in runtime-critical path.

## 11. Deterministic Failure Policy

A node encountering invariant violation must:

1. Emit deterministic structured error.
2. Persist forensic context.
3. Halt transition progression.
4. Require operator intervention or governed recovery path.

Fail-fast behavior is preferred over potentially divergent continued execution.
