#include "blockchain.hpp"
#include "pow.hpp"

namespace {

bool validNextBlock(
    const BlockHeader& header,
    const crypto::Hash256& expectedPreviousHash,
    std::uint32_t expectedBits
) {
    return header.previousHash == expectedPreviousHash
        && header.bits == expectedBits
        && proof::checkProofOfWork(header);
}

} // namespace

Blockchain::Blockchain(std::uint32_t bits)
    : bits_(bits) {}

bool Blockchain::addBlock(const BlockHeader& header) {
    if (!validNextBlock(header, lastHash(), bits_)) {
        return false;
    }

    headers_.push_back(header);

    return true;
}

crypto::Hash256 Blockchain::lastHash() const {
    if (headers_.empty()) {
        return {};
    }

    return headers_.back().hash();
}

bool Blockchain::isValid() const {
    return validate(headers_, bits_);
}

const std::vector<BlockHeader>&
Blockchain::headers() const {
    return headers_;
}

bool Blockchain::validate(
    std::span<const BlockHeader> headers,
    std::uint32_t expectedBits
) {
    crypto::Hash256 previousHash{};

    for (const auto& header : headers) {
        if (!validNextBlock(header, previousHash,
                            expectedBits)) {
            return false;
        }

        previousHash = header.hash();
    }

    return true;
}