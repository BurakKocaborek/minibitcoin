#include "crypto.hpp"

#include <CommonCrypto/CommonDigest.h>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>

namespace crypto {

    Hash256 sha256(std::span<const std::uint8_t> data) {
        if (data.size() > std::numeric_limits<CC_LONG>::max()) {
            throw std::length_error("Input too large");
        }

        Hash256 hash{};

        CC_SHA256(
            data.data(),
            static_cast<CC_LONG>(data.size()),
            hash.data()
        );

        return hash;
    }

    Hash256 doubleSha256(std::span<const std::uint8_t> data) {
        Hash256 firstHash = sha256(data);

        return sha256(firstHash);
    }

    std::string toHex(const Hash256& hash) {
        std::ostringstream stream;

        stream << std::hex << std::setfill('0');

        for (auto byte : hash) {
            stream << std::setw(2)
                   << static_cast<unsigned int>(byte);
        }

        return stream.str();
    }

}