# IronChain

IronChain is an industrial-grade blockchain application framework for building custom chains, validator nodes, smart contracts, and decentralized applications. It is not a single blockchain, but a deterministic factory for blockchains that prioritizes security and replayability over throughput.

## Core Principles

- Absolute determinism across nodes and builds
- Message-driven architecture with strict module isolation
- Pluggable modules and replayable state
- Crash-safe execution and deterministic recovery
- No global mutable state or side effects outside the kernel

## High-Level Architecture

```
Application Layer (DApps / SDK)
Smart Contract Layer (WASM VM)
Runtime Layer (State machine)
Consensus Layer (BFT / PoS)
Network Layer (P2P)
Storage Layer (Merkle + RocksDB)
Crypto Layer (SHA3 / Ed25519)
Kernel (Message bus + scheduler)
```

## Determinism Guarantees

IronChain treats any divergent output under identical input as a fatal error. Determinism is enforced by:

- Kernel-mediated message passing only (no direct module calls)
- Replayable state transitions and deterministic scheduling
- Strictly deterministic WASM execution (no IO/time/randomness)
- No exceptions and no global mutable state in C++

## Documentation

- [Architecture](docs/architecture.md)
- [Kernel & Message Bus](docs/kernel.md)

## Engineering Rules

- C++17 or newer
- RAII only (no raw `new` / `delete`)
- No exceptions, no singletons, no global state
- Result-based error handling
- Sanitizers enabled and deterministic builds
