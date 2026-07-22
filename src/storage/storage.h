#ifndef MINIDB_STORAGE_H
#define MINIDB_STORAGE_H

#include "../common/types.h"
#include "../disk/disk.h"

#include <stddef.h>
#include <stdint.h>

/*
 * Top-level storage engine handle.
 *
 * At this stage it owns only the disk manager.
 *
 * Later it may also own:
 *
 *     buffer pool
 *     B-Tree
 *     allocator
 *     WAL
 */
typedef struct StorageEngine {
    DiskManager disk;

    /*
     * Root page of the main B-Tree.
     *
     * This may remain INVALID_PAGE_ID until B-Tree initialization is added.
     */
    PageId root_page_id;

    /*
     * Whether the engine has been successfully opened.
     * 0 is closed
     * 1 is open
     */
    int is_open;
} StorageEngine;

/*
 * Open or create a database.
 * Returns 0 on success and -1 on failure
 */
int storage_open(
    StorageEngine *engine,
    const char *filename
);

/*
 * Store a key-value pair.
 * Returns 0 on success and -1 on failure
 */
int storage_put(
    StorageEngine *engine,
    const void *key,
    size_t key_size,
    const void *value,
    size_t value_size
);

/*
 * Retrieve a value.
 *
 * The exact ownership rules for value_out will need to be documented when
 * implementing the function.
 */
int storage_get(
    StorageEngine *engine,
    const void *key,
    size_t key_size,
    void **value_out,
    size_t *value_size_out
);

/*
 * Delete a value by key.
 */
int storage_delete(
    StorageEngine *engine,
    const void *key,
    size_t key_size
);

/*
 * Flush and close the engine.
 */
int storage_close(StorageEngine *engine);

#endif