#ifndef MINIDB_TYPES_H
#define MINIDB_TYPES_H

#include <stddef.h>
#include <stdint.h>

/*
 * A page is identified by its position in the database file.
 *
 * Page 0 is normally reserved for database metadata.
 * Page 1 begins at:
 *
 *     1 * PAGE_SIZE
 *
 * Page 20 begins at:
 *
 *     20 * PAGE_SIZE
 */
typedef uint32_t PageId;

/*
 * Offsets inside one page.
 *
 * Our page is 4096 bytes, so uint16_t is more than enough:
 *
 *     maximum uint16_t = 65535
 */
typedef uint16_t PageOffset;

/*
 * Number of cells currently stored inside a page.
 */
typedef uint16_t CellCount;

/*
 * A special page ID meaning:
 *
 *     "there is no page"
 *
 * Useful for sibling pointers, parent pointers, free-list links, etc.
 */
#define INVALID_PAGE_ID UINT32_MAX

#endif