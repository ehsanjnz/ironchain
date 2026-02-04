#include <ironchain/blockchain/Block.h>

#include <sstream>

namespace ironchain::blockchain {
Block::Block(std::size_t index,
             std::string data,
             std::string previousHash,
             std::chrono::system_clock::time_point timestamp)
    : index_(index),
      data_(std::move(data)),
      previousHash_(std::move(previousHash)),
      timestamp_(timestamp),
      hash_(calculateHash(index_, data_, previousHash_, timestamp_)) {}

std::size_t Block::index() const {
  return index_;
}

const std::string &Block::data() const {
  return data_;
}

const std::string &Block::previousHash() const {
  return previousHash_;
}

const std::string &Block::hash() const {
  return hash_;
}

std::chrono::system_clock::time_point Block::timestamp() const {
  return timestamp_;
}

std::string Block::calculateHash(std::size_t index,
                                 const std::string &data,
                                 const std::string &previousHash,
                                 std::chrono::system_clock::time_point timestamp) {
  std::ostringstream payload;
  payload << index << ':' << data << ':' << previousHash << ':'
          << timestamp.time_since_epoch().count();
  std::hash<std::string> hasher;
  return std::to_string(hasher(payload.str()));
}
} // namespace ironchain::blockchain
