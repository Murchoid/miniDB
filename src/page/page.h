#ifndef MINIDB_PAGE_H
#define MINIDB_PAGE_H

#include "../common/constants.h"
#include "../common/types.h"
#include "./cell.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Page types.
 *
 * We are not implementing the B-Tree yet, but defining these now means the
 * page format already understands the kinds of pages the engine will use.
 */
typedef enum PageType {
    /*
     * Database-wide metadata.
     *
     * Page 0 will eventually use this type.
     */
    PAGE_TYPE_META = 1,

    /*
     * B-Tree internal page.
     *
     * Contains separator keys and child page IDs.
     */
    PAGE_TYPE_INTERNAL = 2,

    /*
     * B-Tree leaf page.
     *
     * Contains key-value records.
     */
    PAGE_TYPE_LEAF = 3,

    /*
     * A page that is currently free and can be reused.
     */
    PAGE_TYPE_FREE = 4
} PageType;

/*
 * Flags stored in the page header.
 *
 * Multiple flags can be combined using bitwise OR.
 */
typedef enum PageFlags {
    PAGE_FLAG_NONE       = 0,
    PAGE_FLAG_DIRTY      = 1U << 0,
    PAGE_FLAG_ROOT       = 1U << 1,
    PAGE_FLAG_HAS_NEXT   = 1U << 2,
    PAGE_FLAG_HAS_PREV   = 1U << 3
} PageFlags;

/*
 * Logical representation of the information stored in a page header.
 *
 * WARNING:
 *
 * We will NOT write this struct directly to disk with fwrite().
 *
 * Compiler padding and architecture-specific layout could make that unsafe.
 * We will serialize every field manually into known byte offsets.
 */
typedef struct PageHeader {
    /*
     * Must equal MINIDB_PAGE_MAGIC.
     */
    uint32_t magic;

    /*
     * Binary page format version.
     */
    uint16_t version;

    /*
     * PAGE_TYPE_META, PAGE_TYPE_INTERNAL, PAGE_TYPE_LEAF, etc.
     */
    uint8_t type;

    /*
     * Bit-packed PageFlags.
     */
    uint8_t flags;

    /*
     * Identity of this page.
     */
    PageId page_id;

    /*
     * Number of active cells in this page.
     */
    CellCount cell_count;

    /*
     * First unused byte after the slot directory.
     *
     * Slot entries grow from the beginning of the page toward the end.
     */
    PageOffset free_start;

    /*
     * First byte of the cell-data region.
     *
     * Cell data grows from the end of the page toward the beginning.
     */
    PageOffset free_end;

    /*
     * Optional neighboring pages.
     *
     * These will later support leaf-level range scans.
     */
    PageId next_page_id;
    PageId prev_page_id;

    /*
     * Reserved checksum field.
     *
     * We can initially write zero here and implement checksum verification
     * later.
     */
    uint32_t checksum;
} PageHeader;

/*
 * An in-memory page frame.
 *
 * This is the exact 4096-byte page image read from or written to disk.
 *
 * We keep the binary bytes as the source of truth.
 */
typedef struct Page {
    uint8_t data[MINIDB_PAGE_SIZE];
} Page;

/*
 * Initialise an empty page.
 */
void page_init(
    Page *page,
    PageId page_id,
    PageType type
);

/*
 * Decode the binary header from page->data.
 */
int page_read_header(
    const Page *page,
    PageHeader *header_out
);

/*
 * Encode the logical header into page->data.
 */
int page_write_header(
    Page *page,
    const PageHeader *header
);

/*
 * Validate magic number, version, offsets, and other basic invariants.
 */
bool page_is_valid(const Page *page);

/*
 * Return the number of immediately contiguous free bytes.
 */
size_t page_contiguous_free_space(const Page *page);

/*
 * Return the offset of the cell referenced by slot_index.
 */
int page_get_slot(
    const Page *page,
    CellCount slot_index,
    PageOffset *cell_offset_out
);

/*
 * Write or replace a slot offset.
 */
int page_set_slot(
    Page *page,
    CellCount slot_index,
    PageOffset cell_offset
);

/*
 * Determine whether a cell of serialized_cell_size bytes can fit in the
 * contiguous free area.
 *
 * Space is needed for:
 *
 *     one new slot
 *     the serialized cell bytes
 */
bool page_can_fit(
    const Page *page,
    size_t serialized_cell_size
);

/*
 * Insert a serialized cell into the page.
 *
 * slot_index is the logical position in the slot directory.
 *
 * For now, the caller chooses the slot index. Later, the B-Tree layer will
 * determine the correct sorted insertion point.
 *
 * Returns:
 *     0  on success
 *    -1  if the page does not have enough space or arguments are invalid
 */
int page_insert_cell(
    Page *page,
    CellCount slot_index,
    const uint8_t *cell_data,
    size_t cell_size
);

/*
 * Return a pointer to a serialized cell and the number of readable bytes from
 * its position to the end of the page.
 *
 * The returned pointer refers directly to page->data.
 */
int page_get_cell(
    const Page *page,
    CellCount slot_index,
    const uint8_t **cell_data_out,
    size_t *available_size_out
);

/*
 * Remove a slot from the logical slot directory.
 *
 * In the initial implementation this does not compact the page or overwrite
 * the cell bytes. The cell becomes unreachable garbage.
 */
int page_delete_cell(
    Page *page,
    CellCount slot_index
);
#endif