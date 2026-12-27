#include "block.hpp"
#include "merkle.hpp"

#include <cstddef>

std::array<std::uint8_t, 80>
BlockHeader::serialize() const {
    std::array<std::uint8_t, 80> bytes{};
    std::size_t offset = 0;

    auto writeUint32 = [&](std::uint32_t value) {
        for (int i = 0; i < 4; ++i) {
            bytes[offset++] =
                static_cast<std::uint8_t>(
                    value >> (8 * i)
                );
        }
    };

    auto writeHash = [&](const crypto::Hash256& hash) {
        for (auto byte : hash) {
            bytes[offset++] = byte;
        }
    };

    writeUint32(static_cast<std::uint32_t>(version));
    writeHash(previousHash);
    writeHash(merkleRoot);
    writeUint32(timestamp);
    writeUint32(bits);
    writeUint32(nonce);

    return bytes;
}

crypto::Hash256 BlockHeader::hash() const {
    const auto bytes = serialize();

    return crypto::doubleSha256(bytes);
}

bool Block::updateMerkleRoot() {
    const auto root = merkle::computeRoot(transactions);

    if (!root) {
        return false;
    }

    header.merkleRoot = *root;

    return true;
}

bool Block::hasValidMerkleRoot() const {
    const auto root = merkle::computeRoot(transactions);

    return root && *root == header.merkleRoot;
}