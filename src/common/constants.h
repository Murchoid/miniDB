#ifndef MINIDB_CONSTANTS_H
#define MINIDB_CONSTANTS_H

#include <stdint.h>

/*
 * Every disk page in MiniDB will initially be exactly 4096 bytes.
 *
 * This means page N starts at:
 *
 *     N * 4096
 */
#define MINIDB_PAGE_SIZE 4096U

/*
 * Stored in every page header.
 *
 * ASCII:
 *
 *     P = 0x50
 *     A = 0x41
 *     G = 0x47
 *     E = 0x45
 *
 * This helps us detect invalid or corrupted pages.
 */
#define MINIDB_PAGE_MAGIC 0x50414745U

/*
 * Version of our page format.
 *
 * If we change the binary layout later, we can increment this.
 */
#define MINIDB_PAGE_VERSION 1U

/*
 * We reserve 32 bytes at the beginning of every page for metadata.
 *
 * Even though our initial fields do not use every byte, reserving a fixed
 * amount prevents the header layout from changing every time we add a field.
 */
#define MINIDB_PAGE_HEADER_SIZE 32U

/*
 * Each slot stores the offset of one cell.
 *
 * A PageOffset is uint16_t, so each slot is 2 bytes.
 */
#define MINIDB_SLOT_SIZE 2U

#endif