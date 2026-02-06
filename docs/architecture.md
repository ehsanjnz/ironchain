# IronChain Architecture

## 1. Project Vision

IronChain is a blockchain **application framework** for building independent production-grade chains, not a single chain instance. The framework must support:

- Custom runtime composition for chain-specific logic.
- Deterministic validator node operation.
- Smart-contract deployment and execution.
- DApp-facing SDK and integration APIs.

Design target: platform quality comparable to Substrate, Cosmos SDK, Tendermint-style stacks, and Solana runtime discipline.

## 2. Core Principles

1. **Absolute determinism:** identical inputs produce identical outputs on all nodes.
2. **Message-driven architecture:** module communication only via kernel bus.
3. **Pluggable modules:** explicit interfaces and versioned compatibility.
4. **Crash-safe operation:** deterministic checkpoint/restart semantics.
5. **Replayable state:** full historical replay with byte-identical outcomes.
6. **Security over performance:** reject unsafe optimization paths.
7. **No global mutable state:** module state is explicit and scoped.
8. **No side effects outside kernel:** IO and external effects mediated by kernel.

## 3. Layered System Architecture

| Layer | Responsibilities | Deterministic Constraints |
| --- | --- | --- |
| Application (DApps / SDK) | APIs, tooling, wallets, ops integration | No direct state mutation; runtime-governed effects only |
| Smart Contract (WASM VM) | Contract execution and syscall mediation | No IO/network/filesystem/time/randomness/floating point |
| Runtime (State Machine) | Transaction validation, block application, state transition | Pure STF semantics and atomic commit/rollback |
| Consensus (PoS/BFT) | Proposal, vote, finalization, slashing triggers | Deterministic vote handling and evidence evaluation |
| Network (P2P) | Framing, gossip, peer management, request/response | Deterministic parser and bounded dissemination rules |
| Storage (Merkle + RocksDB) | Canonical state, block/receipt/event persistence | Reproducible roots and ordered writes |
| Crypto (SHA3/Ed25519) | Hashing, signatures, key primitives | Constant-time verification and deterministic encoding |
| Kernel (Bus + Scheduler) | Event loop, routing, task scheduling, plugin lifecycle | Single side-effect boundary and strict isolation |

## 4. Formal State Transition Function

State transition is defined as:

```text
S(n+1) = STF(S(n), B(n))
```

State domain (Merkleized namespaces):

- Accounts
- Contracts
- Balances
- Validators
- Governance

Block application requirements:

- Transactions are applied in canonical order.
- Transition is atomic at block boundary.
- Execution is deterministic.
- Any transition failure triggers rollback to pre-block snapshot.

## 5. Transaction Domain

Canonical transaction types:

- `TRANSFER`
- `CONTRACT_DEPLOY`
- `CONTRACT_CALL`
- `STAKE`
- `UNSTAKE`
- `VOTE`
- `SLASH`

Each type must declare deterministic validation rules, gas accounting behavior, and replay semantics.

## 6. Smart Contract Execution Model

Execution runtime constraints:

- Deterministic WASM runtime.
- No IO, network, filesystem, wall-clock access, randomness, or floating-point semantics.
- Linear memory with gas metering and strict sandboxing.

Permitted syscalls:

- `get_balance`
- `transfer`
- `storage_get`
- `storage_set`
- `emit_event`
- `call_contract`

Safety rules:

- No reentrancy.
- Bounded max call depth.
- Atomic state diff per transaction.
- Deterministic execution across platforms and compilers.

## 7. Gas Model

- Every WASM opcode has a fixed gas cost in the runtime schedule.
- Gas is reserved before execution starts.
- On out-of-gas:
  - Revert state diff.
  - Burn reserved gas.

Gas schedule changes must be governed and versioned to preserve replay correctness by block height.

## 8. Economic Model

- Native token: `IRON`
- Initial supply: `100,000,000`
- Inflation: `3%` yearly (governance controlled)
- Maximum supply: unbounded, policy controlled
- Consensus: PoS BFT
- Minimum stake: `100,000 IRON`

Block reward:

```text
Reward = BaseReward + GasFees
```

Distribution:

- 80% proposer
- 20% validators

Slashing:

- Double sign: 50%
- Invalid block: 30%
- Offline: 1%
- Malicious vote: 70%

Unbonding period:

- 14 days

## 9. Governance

On-chain governance quorum:

- 67%

Governance-managed parameters:

- Inflation
- Rewards
- Slashing

All governance parameter changes must be activation-height scheduled to preserve deterministic replay.

## 10. Determinism and Security Invariants

A chain instance is considered invalid if any two honest nodes processing identical ordered inputs produce divergent outputs.

Mandatory invariants:

- Canonical serialization for all network, storage, and consensus payloads.
- Deterministic scheduler ordering and queue consumption.
- Side effects constrained to kernel-managed boundaries.
- No hidden mutable process-wide state.
- No exception-driven control flow in core execution path.

## 11. Testing and Verification Requirements

Every module and layer must pass:

- Unit tests
- Fuzz tests
- Chaos tests
- Replay determinism tests
- Memory leak checks (target: 0)
- Data race checks (target: 0)

CI/CD must enforce sanitizer coverage and deterministic build configurations.

## 12. Implementation Strategy (Solo Critical Path)

1. Kernel
2. Crypto primitives
3. State engine
4. Block processing + STF
5. Network
6. Consensus
7. VM
8. SDK

Rule: higher layers are blocked until lower layers are fully deterministic, test-complete, and replay-validated.

## 13. C++ Engineering Rules

- C++17 or newer
- RAII only
- No raw `new`/`delete`
- No exceptions
- No singletons
- No global mutable state
- No macros except compile flags
- `Result<T>`-style explicit error propagation
- Sanitizers enabled
- Deterministic builds

## 14. Golden Law

> If two nodes process the same input and produce different output, the system is already dead.
