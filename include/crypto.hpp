#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string>

namespace crypto {

    using Hash256 = std::array<std::uint8_t, 32>;

    Hash256 sha256(std::span<const std::uint8_t> data);

    Hash256 doubleSha256(std::span<const std::uint8_t> data);

    std::string toHex(const Hash256& hash);

}