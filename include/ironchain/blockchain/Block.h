#pragma once

#include <chrono>
#include <string>

namespace ironchain::blockchain {
class Block {
public:
  Block(std::size_t index,
        std::string data,
        std::string previousHash,
        std::chrono::system_clock::time_point timestamp);

  std::size_t index() const;
  const std::string &data() const;
  const std::string &previousHash() const;
  const std::string &hash() const;
  std::chrono::system_clock::time_point timestamp() const;

private:
  std::size_t index_{};
  std::string data_;
  std::string previousHash_;
  std::string hash_;
  std::chrono::system_clock::time_point timestamp_;

  static std::string calculateHash(std::size_t index,
                                   const std::string &data,
                                   const std::string &previousHash,
                                   std::chrono::system_clock::time_point timestamp);
};
} // namespace ironchain::blockchain
