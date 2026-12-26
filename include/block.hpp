#pragma once

#include "crypto.hpp"

#include <array>
#include <cstdint>

struct BlockHeader {
    std::int32_t version = 1;
    crypto::Hash256 previousHash{};
    crypto::Hash256 merkleRoot{};
    std::uint32_t timestamp = 0;
    std::uint32_t bits = 0;
    std::uint32_t nonce = 0;

    std::array<std::uint8_t, 80> serialize() const;

    crypto::Hash256 hash() const;
};