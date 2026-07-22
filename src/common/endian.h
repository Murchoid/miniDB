#ifndef MINIDB_ENDIAN_H
#define MINIDB_ENDIAN_H

#include <stdint.h>

/*
 * MiniDB uses one fixed byte order for all integers stored on disk.
 *
 * We will use big-endian encoding.
 *
 * The important point is not whether we choose big-endian or little-endian.
 * The important point is that the file format uses one explicit byte order
 * regardless of the machine running MiniDB.
 * 
 * All of the functions below assume that the source and destinations are valid,
 * the responsibility of checking them is left to the caller 
 */

/*
 * Encode a 16-bit unsigned integer into exactly 2 bytes.
 */
void encode_u16(uint8_t *destination, uint16_t value);

/*
 * Decode a 16-bit unsigned integer from exactly 2 bytes.
 */
uint16_t decode_u16(const uint8_t *source);

/*
 * Encode a 32-bit unsigned integer into exactly 4 bytes.
 */
void encode_u32(uint8_t *destination, uint32_t value);

/*
 * Decode a 32-bit unsigned integer from exactly 4 bytes.
 */
uint32_t decode_u32(const uint8_t *source);

/*
 * Encode a 64-bit unsigned integer into exactly 8 bytes.
 *
 * We may not need this immediately for the page header, but file sizes,
 * timestamps, log sequence numbers, and counters commonly require 64 bits.
 */
void encode_u64(uint8_t *destination, uint64_t value);

/*
 * Decode a 64-bit unsigned integer from exactly 8 bytes.
 */
uint64_t decode_u64(const uint8_t *source);

#endif