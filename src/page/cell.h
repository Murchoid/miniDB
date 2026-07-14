#ifndef MINIDB_CELL_H
#define MINIDB_CELL_H

#include "../common/types.h"

#include <stddef.h>
#include <stdint.h>

/*
 * Types of cells stored inside pages.
 *
 * Leaf pages contain key-value cells.
 * Internal pages will eventually contain separator-key cells.
 */
typedef enum CellType {
    CELL_TYPE_LEAF = 1,
    CELL_TYPE_INTERNAL = 2
} CellType;

/*
 * Logical representation of a leaf cell.
 *
 * This is an in-memory view.
 *
 * The key and value point to memory owned by the caller unless explicitly
 * documented otherwise by the function returning the cell.
 */
typedef struct LeafCell {
    const uint8_t *key;
    uint16_t key_size;

    const uint8_t *value;
    uint32_t value_size;
} LeafCell;

/*
 * Logical representation of an internal B-Tree cell.
 *
 * It contains:
 *
 *     separator key
 *     child page ID
 *
 * We define the structure now because it belongs to the page format, but we
 * will not fully use it until the B-Tree implementation.
 */
typedef struct InternalCell {
    const uint8_t *key;
    uint16_t key_size;

    PageId child_page_id;
} InternalCell;

/*
 * Serialized leaf cell header:
 *
 * byte 0       : cell type
 * bytes 1-2    : key size
 * bytes 3-6    : value size
 *
 * Total fixed header size: 7 bytes
 */
#define LEAF_CELL_TYPE_OFFSET       0U
#define LEAF_CELL_KEY_SIZE_OFFSET   1U
#define LEAF_CELL_VALUE_SIZE_OFFSET 3U
#define LEAF_CELL_HEADER_SIZE       7U

/*
 * Serialized internal cell header:
 *
 * byte 0       : cell type
 * bytes 1-2    : key size
 * bytes 3-6    : child page ID
 *
 * Total fixed header size: 7 bytes
 */
#define INTERNAL_CELL_TYPE_OFFSET          0U
#define INTERNAL_CELL_KEY_SIZE_OFFSET      1U
#define INTERNAL_CELL_CHILD_PAGE_OFFSET    3U
#define INTERNAL_CELL_HEADER_SIZE          7U

/*
 * Calculate the serialized size of a leaf cell.
 *
 * Result:
 *
 *     LEAF_CELL_HEADER_SIZE + key_size + value_size
 */
size_t leaf_cell_serialized_size(
    uint16_t key_size,
    uint32_t value_size
);

/*
 * Encode a leaf cell into destination.
 *
 * destination_size specifies the number of writable bytes available.
 *
 * Returns:
 *     0  on success
 *    -1  if the destination is too small or arguments are invalid
 */
int leaf_cell_encode(
    uint8_t *destination,
    size_t destination_size,
    const LeafCell *cell
);

/*
 * Decode a leaf cell from serialized bytes.
 *
 * The resulting key and value pointers may point directly into source.
 * No allocation is required for the initial implementation.
 *
 * Returns:
 *     0  on success
 *    -1  if the cell is malformed or truncated
 */
int leaf_cell_decode(
    const uint8_t *source,
    size_t source_size,
    LeafCell *cell_out
);

/*
 * Calculate the serialized size of an internal cell.
 */
size_t internal_cell_serialized_size(uint16_t key_size);

/*
 * Encode an internal cell.
 */
int internal_cell_encode(
    uint8_t *destination,
    size_t destination_size,
    const InternalCell *cell
);

/*
 * Decode an internal cell.
 */
int internal_cell_decode(
    const uint8_t *source,
    size_t source_size,
    InternalCell *cell_out
);

#endif