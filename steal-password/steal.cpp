#include "verify.h"

#include <cstdint>
#include <cstring>

static int ReadI32(const uint8_t* p) {
    int v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

int StealPassword() {
    const auto* code =
        reinterpret_cast<const uint8_t*>(reinterpret_cast<const void*>(&DoSecretStuff));

    constexpr std::size_t kScan = 256;

    for (std::size_t i = 0; i + 8 < kScan; ++i) {
        if (code[i] == 0x81 && code[i + 1] == 0x7d && code[i + 2] == 0x08) {
            return ReadI32(code + i + 3);
        }

        if (code[i] == 0x81 && code[i + 1] == 0x7d && code[i + 2] == 0xfc) {
            return ReadI32(code + i + 3);
        }

        if (code[i] == 0x81 && code[i + 1] == 0xff) {
            return ReadI32(code + i + 2);
        }

        if (code[i] == 0x3d) {
            return ReadI32(code + i + 1);
        }
    }

    for (int sc = 0; sc <= 99999; ++sc) {
        int p = GetPassword(sc);
        if (DoSecretStuff(p)) {
            return p;
        }
    }

    return 0;
}
