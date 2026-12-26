#include "block.hpp"
#include "crypto.hpp"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <span>
#include <string>

namespace {

void testGenesisBlock() {
    BlockHeader genesis;

    genesis.version   = 1;
    genesis.timestamp = 1231006505;
    genesis.bits      = 0x1d00ffff;
    genesis.nonce     = 2083236893;

    genesis.merkleRoot = {
        0x3b, 0xa3, 0xed, 0xfd,
        0x7a, 0x7b, 0x12, 0xb2,
        0x7a, 0xc7, 0x2c, 0x3e,
        0x67, 0x76, 0x8f, 0x61,
        0x7f, 0xc8, 0x1b, 0xc3,
        0x88, 0x8a, 0x51, 0x32,
        0x3a, 0x9f, 0xb8, 0xaa,
        0x4b, 0x1e, 0x5e, 0x4a
    };

    auto hash = genesis.hash();

    // Reverse byte order for Bitcoin-style display.
    std::reverse(hash.begin(), hash.end());

    std::cout << "Genesis block hash: "
              << crypto::toHex(hash) << '\n';
}

void testCrypto() {
    const std::string message = "hello";

    const auto bytes = std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t*>(message.data()),
        message.size()
    );

    const auto hash = crypto::sha256(bytes);
    const auto doubleHash = crypto::doubleSha256(bytes);

    std::cout << "Message: " << message << '\n';
    std::cout << "SHA-256: " << crypto::toHex(hash) << '\n';
    std::cout << "Double SHA-256: "
              << crypto::toHex(doubleHash) << '\n';
}

} // namespace

int main() {
    std::cout << "=== Cryptographic Hashing ===\n";
    testCrypto();

    std::cout << "\n=== Genesis Block ===\n";
    testGenesisBlock();

    return 0;
}