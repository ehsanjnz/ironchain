# IronChain

IronChain is an industrial-grade blockchain application framework implemented in C++ with deterministic execution guarantees and strict module isolation.

## Current Implementation Status

This repository now includes a **real code foundation** for the framework (not only docs):

- Deterministic kernel runtime (`Kernel`) with event loop and scheduler queue.
- Message bus contract (`Message`) with priority + sequence ordering.
- Module contract (`Module`) with lifecycle hooks.
- Result-based error handling (`Result<T>`) with no exceptions.
- Node bootstrap binary (`ironchain_node`).
- Kernel tests runnable via CTest.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/ironchain_node
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

## Architecture Docs

- [Architecture](docs/architecture.md)
- [Kernel, Message Bus, and Network Contract](docs/kernel.md)
