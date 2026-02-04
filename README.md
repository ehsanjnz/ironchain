# IronChain

IronChain is a professional-grade, C++ MVC-oriented blockchain framework that helps teams build maintainable, modular distributed ledger applications. The framework separates concerns by keeping blockchain data (Models), application behavior (Controllers), and presentation or integration layers (Views) cleanly isolated.

## Goals
- **MVC-first architecture** to keep blockchain domain logic separate from interfaces and services.
- **Production-ready foundations** with extensible primitives for blocks, chains, and validation.
- **Modern C++** interface design with a focus on readability and testability.

## Project Layout
```
include/ironchain/
  blockchain/        # Core blockchain primitives (Model layer)
  mvc/               # MVC abstractions
src/                 # Core implementations
```

## Quick Start
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Using IronChain
```cpp
#include <ironchain/blockchain/Blockchain.h>

int main() {
  ironchain::blockchain::Blockchain chain;
  chain.addBlock("Genesis data");
  chain.addBlock("Second block");

  return chain.isValid() ? 0 : 1;
}
```

## License
MIT
