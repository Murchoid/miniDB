/*
XXH64 — Mental Model & Structure Overview
----------------------------------------

This implementation follows the canonical XXH64 design. The goal is not
cryptographic security, but extremely fast, well-distributed hashing for
hash tables, interners, and systems code.

High-level structure:

  helpers → bulk processing → tail processing → final avalanche

Key ideas to keep in mind when reading or modifying this code:

1) Safe raw memory access
   ----------------------
   All reads use memcpy-based helpers (read_u64/read_u32) instead of casts.
   This avoids undefined behavior from unaligned access and strict aliasing,
   while still compiling to optimal machine code.

2) Bit rotation
   ------------
   Rotations are used instead of shifts to preserve information while moving
   entropy across bit positions. This is essential for avalanche behavior.

3) Core mixing primitive (xxh64_round)
   -----------------------------------
   This is the atomic mixing step:
     - multiply input by a large prime
     - add to accumulator
     - rotate
     - multiply again
   It is reused conceptually throughout the algorithm.

4) Parallel accumulation (v1..v4)
   -------------------------------
   Large inputs are processed using four independent 64-bit accumulators.
   This enables instruction-level parallelism, hides multiplication latency,
   and improves early diffusion. Input is consumed in 32-byte stripes
   (4 × 64-bit words) for cache-friendly, branch-free processing.

5) Accumulator merge
   ------------------
   After bulk processing, the four lanes are rotated differently, combined,
   and re-mixed into a single hash value. This step collapses parallel state
   while preserving entropy from each lane.

6) Small-input path
   ----------------
   For inputs smaller than 32 bytes, no parallel lanes are used. The hash
   starts from a seed + prime base to ensure reasonable diffusion without
   unnecessary overhead.

7) Length mixing
   --------------
   The total input length is always added to the hash. This prevents prefix
   collisions and ensures that size is part of the hash identity.

8) Tail processing
   ---------------
   Remaining bytes are processed in descending order of size:
     - 8-byte chunks
     - 4-byte chunk
     - individual bytes
   Each step uses appropriate mixing to ensure every byte influences the
   final hash. Many hash bugs occur in this phase if done incorrectly.

9) Final avalanche
   ----------------
   A sequence of XOR-shifts and multiplications destroys any remaining
   structure and guarantees strong diffusion. Even low-entropy or patterned
   inputs should produce well-distributed output.

Important notes:
- This is a non-cryptographic hash. Do not use it for security purposes.
- Collisions are expected and must be handled by the caller (e.g. strcmp on
  hash match in a string interner).
- Correctness depends more on structure and ordering than on memorizing
  constants.

If all phases above are present and correctly ordered, the implementation
is likely sound.
*/

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

#define XXH_PRIME64_1 11400714785074694791ULL
#define XXH_PRIME64_2 14029467366897019727ULL
#define XXH_PRIME64_3 1609587929392839161ULL
#define XXH_PRIME64_4 9650029242287828579ULL
#define XXH_PRIME64_5 2870177450012600261ULL

#define rotl64(x,r) (((x) << (r)) | ((x) >> (64 - (r))))

static inline uint64_t read_u64(const char *ptr)
{
    uint64_t val;

    memcpy(&val, ptr, sizeof(val));

    return val;
}

static inline uint32_t read_u32(const char *ptr)
{
    uint32_t val;

    memcpy(&val, ptr, sizeof(val));

    return val;
}

static inline uint64_t xxh64_round(uint64_t acc, uint64_t input)
{
    acc += input * XXH_PRIME64_2;
    acc = rotl64(acc, 31);
    acc *= XXH_PRIME64_1;

    return acc;
}
uint64_t xxh64(const void *input, size_t len, uint64_t seed);