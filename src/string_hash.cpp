#include "string_hash.hpp"
#include "picosha2.h"

namespace server {
namespace {
// Constant time memcpy, it's not perfect but good enough for us
bool secure_memcmp(const void *trusted, const void *untrusted, size_t len_trusted, size_t len_untrusted) {
    const volatile uint8_t *ptrusted = (const volatile uint8_t *)trusted;
    const volatile uint8_t *puntrusted = (const volatile uint8_t *)untrusted;

    const volatile uint8_t dummy = 0;
    const volatile uint8_t *src = (len_untrusted > 0) ? puntrusted : &dummy;
    const size_t max_idx = (len_untrusted > 0) ? (len_untrusted - 1) : 0;

    uint8_t diff = 0;
    for (size_t i = 0; i < len_trusted; i++) {
        const size_t idx = (i < len_untrusted) ? i : max_idx;
        diff |= ptrusted[i] ^ src[idx];
    }

    return (diff == 0) & (len_trusted == len_untrusted);
}
} // namespace

using SecureHash = std::array<picosha2::byte_t, picosha2::k_digest_size>;

SecureHash secure_hash(std::string_view s) noexcept {
    SecureHash fres;
    picosha2::hash256(s.begin(), s.end(), fres.begin(), fres.end());
    return fres;
}

std::string bytes_to_hex(std::span<const unsigned char> bytes) { return picosha2::bytes_to_hex_string(bytes); }

bool is_secure_hash_hex(std::string_view s) noexcept {
    if (s.size() != 64)
        return false;

    for (char c : s) {
        const bool is_hex = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
        if (!is_hex)
            return false;
    }

    return true;
}

bool secure_equals(std::string_view trusted, std::string_view untrusted) noexcept {
    return secure_memcmp(trusted.data(), untrusted.data(), trusted.size(), untrusted.size());
}
bool secure_equals(std::span<const unsigned char> trusted, std::span<const unsigned char> untrusted) noexcept {
    return secure_memcmp(trusted.data(), untrusted.data(), trusted.size(), untrusted.size());
}
} // namespace server
