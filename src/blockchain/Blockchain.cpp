#include <ironchain/blockchain/Blockchain.h>

#include <chrono>

namespace ironchain::blockchain {
Blockchain::Blockchain() : chain_{createGenesisBlock()} {}

const std::vector<Block> &Blockchain::blocks() const {
  return chain_;
}

void Blockchain::addBlock(const std::string &data) {
  const Block &lastBlock = chain_.back();
  chain_.emplace_back(lastBlock.index() + 1,
                      data,
                      lastBlock.hash(),
                      std::chrono::system_clock::now());
}

bool Blockchain::isValid() const {
  for (std::size_t i = 1; i < chain_.size(); ++i) {
    const Block &current = chain_[i];
    const Block &previous = chain_[i - 1];
    if (current.previousHash() != previous.hash()) {
      return false;
    }
  }
  return true;
}

Block Blockchain::createGenesisBlock() {
  return Block(0,
               "Genesis Block",
               "0",
               std::chrono::system_clock::now());
}
} // namespace ironchain::blockchain
