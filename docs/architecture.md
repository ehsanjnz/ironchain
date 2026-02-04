# IronChain Architecture

## Vision

IronChain is a blockchain application framework for building production-grade blockchains with deterministic execution, modularity, and crash-safe recovery. It is a full-stack system designed to match the rigor of Substrate, Cosmos SDK, and similar platforms, while remaining strictly message-driven and deterministic.

## Layered Architecture

| Layer | Responsibility | Determinism Constraints |
| --- | --- | --- |
| Application (SDK/DApps) | Tooling and APIs for chain developers and operators | No direct kernel side effects |
| Smart Contract (WASM VM) | Deterministic WASM runtime and syscalls | No IO, time, RNG, or floating point |
| Runtime | State machine, transaction validation, module orchestration | Pure, replayable state transitions |
| Consensus | BFT/PoS consensus, validator set changes | Deterministic vote handling |
| Network | P2P, gossip, block/tx propagation | Deterministic frame parsing and rules |
| Storage | Merkleized state + RocksDB | Reproducible state roots |
| Crypto | Hashing, signatures, key management | Constant-time verification |
| Kernel | Message bus, scheduler, isolation | Single source of side effects |

## Critical Invariants

1. **Determinism:** For any identical input stream, node outputs must be identical.
2. **Isolation:** Modules never call each other directly; all communication is via the message bus.
3. **Replayability:** The state transition function (STF) can replay historical blocks and reconstruct state without external dependencies.
4. **Crash Safety:** Every module can restart and continue from deterministic checkpoints.
5. **Security First:** Security invariants take priority over performance optimizations.

## State Transition Function (STF)

Formal definition:

```
S(n+1) = STF(S(n), B(n))
```

- State is a Merkle tree containing Accounts, Contracts, Balances, Validators, and Governance.
- Blocks apply transactions in order, atomically.
- On any failure: rollback, emit deterministic error, and preserve prior state.

## Transaction Types

- TRANSFER
- CONTRACT_DEPLOY
- CONTRACT_CALL
- STAKE
- UNSTAKE
- VOTE
- SLASH

## Gas Model

- Fixed gas cost per WASM opcode.
- Gas is reserved before execution begins.
- Gas exhaustion rolls back state and burns the reserved gas.

## Economic Model

- Native token: **IRON**
- Initial supply: 100M
- Inflation: 3% yearly (governance-controlled)
- Minimum stake: 100,000 IRON
- Block reward: `BaseReward + GasFees`
  - 80% proposer
  - 20% validators
- Slashing:
  - Double sign: 50%
  - Invalid block: 30%
  - Offline: 1%
  - Malicious vote: 70%
- Unbonding period: 14 days

## Governance

- On-chain voting with a quorum of 67%
- Governance can change inflation, rewards, and slashing parameters

## Implementation Strategy (Solo Edition)

1. Kernel
2. Crypto primitives
3. State engine
4. Blocks + STF
5. Network
6. Consensus
7. VM
8. SDK

Higher layers are blocked until lower layers are fully deterministic and tested.
