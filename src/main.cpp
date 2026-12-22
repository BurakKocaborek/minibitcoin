#include "crypto.hpp"

#include <iostream>
#include <string>

int main() {
    const std::string message = "hello";

    auto bytes = std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t*>(message.data()),
        message.size()
    );

    auto hash = crypto::sha256(bytes);
    auto doubleHash = crypto::doubleSha256(bytes);

    std::cout << "Message: " << message << '\n';
    std::cout << "SHA-256: "
              << crypto::toHex(hash) << '\n';

    std::cout << "Double SHA-256: "
              << crypto::toHex(doubleHash) << '\n';

    return 0;
}