#pragma once

#include "block.hpp"

#include <span>
#include <vector>

class Blockchain {
public:
    explicit Blockchain(std::uint32_t bits);

    bool addBlock(const BlockHeader& header);

    bool isValid() const;

    crypto::Hash256 lastHash() const;

    const std::vector<BlockHeader>& headers() const;

    static bool validate(
        std::span<const BlockHeader> headers,
        std::uint32_t expectedBits
    );

private:
    std::uint32_t bits_;
    std::vector<BlockHeader> headers_;
};