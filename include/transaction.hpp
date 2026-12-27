#pragma once

#include "crypto.hpp"

#include <cstdint>
#include <vector>


struct OutPoint {
    crypto::Hash256 txid{};
    std::uint32_t index = 0;
};

struct TxIn {
    OutPoint previousOutput;
    std::vector<std::uint8_t> scriptSig;

    std::uint32_t sequence = 0xffffffff;
};

struct TxOut {
    std::int64_t value = 0;
    std::vector<std::uint8_t> scriptPubKey;
};

struct Transaction {
    std::int32_t version = 1;

    std::vector<TxIn> inputs;
    std::vector<TxOut> outputs;

    std::uint32_t locktime = 0;

    std::vector<std::uint8_t> serialize() const;

    crypto::Hash256 id() const;
};