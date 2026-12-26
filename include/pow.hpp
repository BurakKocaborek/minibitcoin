#pragma once

#include "block.hpp"

#include <optional>

namespace proof {

    std::optional<crypto::Hash256>
    decodeTarget(std::uint32_t bits);

    bool checkProofOfWork(const BlockHeader& header);

    bool mineBlock(
    BlockHeader& header,
    std::uint64_t maxAttempts
);

}