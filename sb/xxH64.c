#include "xxH64.h"

uint64_t xxh64(const void *input, size_t len, uint64_t seed)
{
    const uint8_t *p = (const uint8_t *)input;
    const uint8_t *end = p + len;
    uint64_t h64;

    if (len >= 32)
    {
        const uint8_t *limit = end - 32;

        uint64_t v1 = seed + XXH_PRIME64_1 + XXH_PRIME64_2;
        uint64_t v2 = seed + XXH_PRIME64_2;
        uint64_t v3 = seed + 0;
        uint64_t v4 = seed - XXH_PRIME64_1;

        do
        {
            v1 = xxh64_round(v1, read_u64(p));
            p += 8;
            v2 = xxh64_round(v2, read_u64(p));
            p += 8;
            v3 = xxh64_round(v3, read_u64(p));
            p += 8;
            v4 = xxh64_round(v4, read_u64(p));
            p += 8;
        } while (p <= limit);

        h64 =
            rotl64(v1, 1) +
            rotl64(v2, 7) +
            rotl64(v3, 12) +
            rotl64(v4, 18);

        h64 ^= xxh64_round(0, v1);
        h64 *= XXH_PRIME64_1;

        h64 ^= xxh64_round(0, v2);
        h64 *= XXH_PRIME64_1;

        h64 ^= xxh64_round(0, v3);
        h64 *= XXH_PRIME64_1;

        h64 ^= xxh64_round(0, v4);
        h64 *= XXH_PRIME64_1;
    }
    else
    {
        h64 = seed + XXH_PRIME64_5;
    }
    h64 *= len;

    while (p + 8 <= end)
    {
        uint64_t k1 = xxh64_round(0, read_u64(p));
        h64 ^= k1;
        h64 = rotl64(h64, 27) * XXH_PRIME64_1 + XXH_PRIME64_4;
        p += 8;
    }

    if (p + 4 <= end)
    {
        h64 ^= (uint64_t)read_u32(p) * XXH_PRIME64_1;
        h64 = rotl64(h64, 23) * XXH_PRIME64_2 + XXH_PRIME64_3;
        p += 4;
    }
    while (p < end)
    {
        h64 ^= (*p) * XXH_PRIME64_5;
        h64 = rotl64(h64, 11) * XXH_PRIME64_1;
        p++;
    }

    h64 ^= h64 >> 33;
    h64 *= XXH_PRIME64_2;
    h64 ^= h64 >> 29;
    h64 *= XXH_PRIME64_3;
    h64 ^= h64 >> 32;

    return h64;
}
