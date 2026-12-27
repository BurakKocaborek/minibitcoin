#include "block.hpp"
#include "crypto.hpp"
#include "pow.hpp"
#include "blockchain.hpp"
#include "transaction.hpp"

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

              std::cout << "Proof of Work: "
          << (proof::checkProofOfWork(genesis)
              ? "VALID"
              : "INVALID")
          << '\n';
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

void testMining() {
    BlockHeader block;

    block.version = 1;
    block.timestamp = 1231006505;
    block.bits = 0x2000ffff;
    block.nonce = 0;

    std::cout << "Mining block...\n";

    if (proof::mineBlock(block, 1000000)) {
        auto hash = block.hash();

        std::reverse(hash.begin(), hash.end());

        std::cout << "Nonce: " << block.nonce << '\n';
        std::cout << "Hash: "
                  << crypto::toHex(hash) << '\n';

        std::cout << "Proof of Work: "
                  << (proof::checkProofOfWork(block)
                      ? "VALID"
                      : "INVALID")
                  << '\n';
    } else {
        std::cout << "Mining failed.\n";
    }
}

void testBlockchain() {
    constexpr std::uint32_t bits = 0x2000ffff;

    Blockchain chain(bits);

    for (std::uint32_t i = 0; i < 3; ++i) {
        BlockHeader block;

        block.previousHash = chain.lastHash();
        block.timestamp = 1231006505 + i;
        block.bits = bits;

        if (!proof::mineBlock(block, 1000000)) {
            std::cout << "Mining failed.\n";
            return;
        }

        if (!chain.addBlock(block)) {
            std::cout << "Block rejected.\n";
            return;
        }

        auto hash = block.hash();

        std::reverse(hash.begin(), hash.end());

        std::cout << "Block " << i << '\n';
        std::cout << "  Nonce: " << block.nonce << '\n';
        std::cout << "  Hash: "
                  << crypto::toHex(hash) << '\n';
    }

    std::cout << "Blockchain: "
              << (chain.isValid() ? "VALID" : "INVALID")
              << '\n';

    // Copy the blockchain and modify its first block.
    auto tampered = chain.headers();

    tampered[0].nonce++;

    std::cout << "Tampered blockchain: "
              << (Blockchain::validate(tampered, bits)
                  ? "VALID"
                  : "INVALID")
              << '\n';
}

void testTransaction() {
    Transaction tx;

    TxIn input;
    input.previousOutput.txid.fill(0x11);
    input.previousOutput.index = 0;

    tx.inputs.push_back(input);

    tx.outputs.push_back({90000, {0x51}});
    tx.outputs.push_back({9000, {0x51}});

    auto txid = tx.id();

    std::reverse(txid.begin(), txid.end());

    std::cout << "Inputs: " << tx.inputs.size() << '\n';
    std::cout << "Outputs: " << tx.outputs.size() << '\n';

    std::cout << "Serialized size: "
              << tx.serialize().size()
              << " bytes\n";

    std::cout << "Transaction ID: "
              << crypto::toHex(txid) << '\n';
}

void testMerkleTree() {
    Block block;

    for (std::uint32_t i = 0; i < 3; ++i) {
        Transaction tx;

        TxIn input;
        input.previousOutput.txid.fill(0x11);
        input.previousOutput.index = i;

        tx.inputs.push_back(input);
        tx.outputs.push_back({1000 + i, {0x51}});

        block.transactions.push_back(tx);
    }

    if (!block.updateMerkleRoot()) {
        std::cout << "Merkle root calculation failed.\n";
        return;
    }

    std::cout << "Transactions: "
              << block.transactions.size() << '\n';

    std::cout << "Merkle root: "
              << crypto::toHex(block.header.merkleRoot)
              << '\n';

    std::cout << "Merkle root verification: "
              << (block.hasValidMerkleRoot()
                  ? "VALID" : "INVALID")
              << '\n';

    // Modify one transaction.
    block.transactions[0].outputs[0].value++;

    std::cout << "After transaction modification: "
              << (block.hasValidMerkleRoot()
                  ? "VALID" : "INVALID")
              << '\n';
}

} // namespace

int main() {
    std::cout << "=== Cryptographic Hashing ===\n";
    testCrypto();

    std::cout << "\n=== Genesis Block ===\n";
    testGenesisBlock();

    std::cout << "\n=== Mining ===\n";
    testMining();

    std::cout << "\n=== Blockchain ===\n";
    testBlockchain();

    std::cout << "\n=== Transaction ===\n";
    testTransaction();

    std::cout << "\n=== Merkle Tree ===\n";
    testMerkleTree();

    return 0;
}