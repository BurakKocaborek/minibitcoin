#pragma once

#include "transaction.hpp"

#include <optional>
#include <span>

namespace merkle {

    std::optional<crypto::Hash256>
    computeRoot(std::span<const Transaction> transactions);

}