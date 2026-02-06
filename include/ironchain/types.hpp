#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace ironchain {

using Byte = std::uint8_t;
using ByteBuffer = std::vector<Byte>;
using ModuleID = std::uint16_t;

enum class MessageType : std::uint16_t {
    Handshake = 1,
    PeerList,
    Block,
    Tx,
    BlockRequest,
    BlockResponse,
    StateRequest,
    StateResponse,
    Ping,
    Pong,
    ConsensusVote,
    SlashProof,
    Internal,
};

enum class MessagePriority : std::uint8_t {
    Critical = 0,
    High = 1,
    Normal = 2,
    Low = 3,
};

inline std::string toString(MessageType type) {
    switch (type) {
        case MessageType::Handshake:
            return "Handshake";
        case MessageType::PeerList:
            return "PeerList";
        case MessageType::Block:
            return "Block";
        case MessageType::Tx:
            return "Tx";
        case MessageType::BlockRequest:
            return "BlockRequest";
        case MessageType::BlockResponse:
            return "BlockResponse";
        case MessageType::StateRequest:
            return "StateRequest";
        case MessageType::StateResponse:
            return "StateResponse";
        case MessageType::Ping:
            return "Ping";
        case MessageType::Pong:
            return "Pong";
        case MessageType::ConsensusVote:
            return "ConsensusVote";
        case MessageType::SlashProof:
            return "SlashProof";
        case MessageType::Internal:
            return "Internal";
    }

    return "Unknown";
}

} // namespace ironchain
