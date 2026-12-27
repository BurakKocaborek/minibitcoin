#include "merkle.hpp"

#include <algorithm>
#include <array>
#include <vector>

namespace merkle {

std::optional<crypto::Hash256>
computeRoot(std::span<const Transaction> transactions) {
    if (transactions.empty()) {
        return std::nullopt;
    }

    std::vector<crypto::Hash256> level;

    for (const auto& tx : transactions) {
        level.push_back(tx.id());
    }

    while (level.size() > 1) {
        std::vector<crypto::Hash256> nextLevel;

        for (std::size_t i = 0; i < level.size(); i += 2) {
            const auto& left = level[i];

            const bool hasRight = i + 1 < level.size();

            const auto& right =
                hasRight ? level[i + 1] : left;

            // Reject ambiguous duplicate sibling hashes.
            if (hasRight && left == right) {
                return std::nullopt;
            }

            std::array<std::uint8_t, 64> combined{};

            std::copy(left.begin(), left.end(),
                      combined.begin());

            std::copy(right.begin(), right.end(),
                      combined.begin() + 32);

            nextLevel.push_back(
                crypto::doubleSha256(combined)
            );
        }

        level = std::move(nextLevel);
    }

    return level.front();
}

}