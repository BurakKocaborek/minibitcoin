#include "transaction.hpp"

#include <cstddef>

namespace {

void writeLE(
    std::vector<std::uint8_t>& bytes,
    std::uint64_t value,
    std::size_t width
) {
    for (std::size_t i = 0; i < width; ++i) {
        bytes.push_back(
            static_cast<std::uint8_t>(value >> (8 * i))
        );
    }
}

void writeCompactSize(
    std::vector<std::uint8_t>& bytes,
    std::uint64_t value
) {
    if (value < 253) {
        writeLE(bytes, value, 1);
    } else if (value <= 0xffff) {
        bytes.push_back(0xfd);
        writeLE(bytes, value, 2);
    } else if (value <= 0xffffffff) {
        bytes.push_back(0xfe);
        writeLE(bytes, value, 4);
    } else {
        bytes.push_back(0xff);
        writeLE(bytes, value, 8);
    }
}

} // namespace

std::vector<std::uint8_t>
Transaction::serialize() const {
    std::vector<std::uint8_t> bytes;

    writeLE(bytes, static_cast<std::uint32_t>(version), 4);

    writeCompactSize(bytes, inputs.size());

    for (const auto& input : inputs) {
        const auto& txid = input.previousOutput.txid;

        bytes.insert(bytes.end(), txid.begin(), txid.end());

        writeLE(bytes, input.previousOutput.index, 4);

        writeCompactSize(bytes, input.scriptSig.size());

        bytes.insert(bytes.end(),
                     input.scriptSig.begin(),
                     input.scriptSig.end());

        writeLE(bytes, input.sequence, 4);
    }

    writeCompactSize(bytes, outputs.size());

    for (const auto& output : outputs) {
        writeLE(bytes,
                static_cast<std::uint64_t>(output.value), 8);

        writeCompactSize(bytes, output.scriptPubKey.size());

        bytes.insert(bytes.end(),
                     output.scriptPubKey.begin(),
                     output.scriptPubKey.end());
    }

    writeLE(bytes, locktime, 4);

    return bytes;
}

crypto::Hash256 Transaction::id() const {
    const auto bytes = serialize();

    return crypto::doubleSha256(bytes);
}