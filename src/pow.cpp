#include "pow.hpp"
#include <limits>

#include <algorithm>

namespace proof {

std::optional<crypto::Hash256>
decodeTarget(std::uint32_t bits) {
    const int exponent = bits >> 24;

    const std::uint32_t coefficient = bits & 0x007fffff;

    const bool negative = (bits & 0x00800000) != 0;

    if (negative || coefficient == 0) {
        return std::nullopt;
    }

    crypto::Hash256 target{};

    for (int i = 0; i < 3; ++i) {
        const auto byte = static_cast<std::uint8_t>(
            coefficient >> (8 * (2 - i))
        );

        const int index = 32 - exponent + i;

        if (index < 0) {
            if (byte != 0) {
                return std::nullopt;
            }
        } else if (index < 32) {
            target[index] = byte;
        }
    }

    if (std::all_of(target.begin(), target.end(),
                    [](auto byte) { return byte == 0; })) {
        return std::nullopt;
    }

    return target;
}

bool checkProofOfWork(const BlockHeader& header) {
    const auto target = decodeTarget(header.bits);

    if (!target) {
        return false;
    }

    auto hash = header.hash();

    // Convert the raw digest to big-endian numerical order.
    std::reverse(hash.begin(), hash.end());

    return hash <= *target;
}

bool mineBlock(
    BlockHeader& header,
    std::uint64_t maxAttempts
) {
    const auto target = decodeTarget(header.bits);

    if (!target) {
        return false;
    }

    std::uint64_t nonce = header.nonce;

    for (std::uint64_t attempts = 0;
         attempts < maxAttempts &&
         nonce <= std::numeric_limits<std::uint32_t>::max();
         ++attempts, ++nonce) {

        header.nonce = static_cast<std::uint32_t>(nonce);

        auto hash = header.hash();

        std::reverse(hash.begin(), hash.end());

        if (hash <= *target) {
            return true;
        }
    }

    return false;
}

}