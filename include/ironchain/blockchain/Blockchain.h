#pragma once

#include <string>
#include <vector>

#include <ironchain/blockchain/Block.h>

namespace ironchain::blockchain {
class Blockchain {
public:
  Blockchain();

  const std::vector<Block> &blocks() const;
  void addBlock(const std::string &data);
  bool isValid() const;

private:
  std::vector<Block> chain_;

  static Block createGenesisBlock();
};
} // namespace ironchain::blockchain
