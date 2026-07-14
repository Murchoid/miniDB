#ifndef MINIDB_DISK_H
#define MINIDB_DISK_H

#include "../common/constants.h"
#include "../common/types.h"

#include <stddef.h>
#include <stdint.h>

/*
 * DiskManager owns the operating-system file descriptor.
 *
 * Its responsibility is deliberately narrow:
 *
 *     - open the database file
 *     - close the database file
 *     - read exactly one page
 *     - write exactly one page
 *     - allocate a new page
 *
 * It does not understand records, keys, values, or B-Trees.
 */
typedef struct DiskManager {
    /*
     * Unix file descriptor returned by open().
     *
     * -1 means that no file is currently open.
     */
    int fd;

    /*
     * Size of every page in this database.
     *
     * Initially always MINIDB_PAGE_SIZE.
     */
    uint32_t page_size;

    /*
     * Number of pages currently present in the file.
     *
     * For a 12,288-byte file using 4096-byte pages:
     *
     *     page_count = 3
     */
    uint64_t page_count;
} DiskManager;

/*
 * Open or create a database file.
 *
 * Returns:
 *     0  on success
 *    -1  on failure
 */
int disk_open(DiskManager *disk, const char *filename);

/*
 * Close the underlying file.
 */
int disk_close(DiskManager *disk);

/*
 * Read one full page into buffer.
 *
 * buffer must have space for disk->page_size bytes.
 */
int disk_read_page(
    DiskManager *disk,
    PageId page_id,
    uint8_t *buffer
);

/*
 * Write one full page from buffer.
 *
 * buffer must contain disk->page_size bytes.
 */
int disk_write_page(
    DiskManager *disk,
    PageId page_id,
    const uint8_t *buffer
);

/*
 * Add a new empty page to the end of the file.
 *
 * The newly allocated page ID is written to page_id_out.
 */
int disk_allocate_page(
    DiskManager *disk,
    PageId *page_id_out
);

/*
 * Ensure buffered file changes reach persistent storage.
 */
int disk_sync(DiskManager *disk);

#endif