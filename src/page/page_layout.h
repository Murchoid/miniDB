#ifndef MINIDB_PAGE_LAYOUT_H
#define MINIDB_PAGE_LAYOUT_H

/*
 * Exact byte locations of fields in the serialized page header.
 *
 * These constants define the actual file format.
 *
 * Changing them later changes how existing database files are interpreted.
 */

/* uint32_t */
#define PAGE_HEADER_MAGIC_OFFSET          0U

/* uint16_t */
#define PAGE_HEADER_VERSION_OFFSET        4U

/* uint8_t */
#define PAGE_HEADER_TYPE_OFFSET           6U

/* uint8_t */
#define PAGE_HEADER_FLAGS_OFFSET          7U

/* uint32_t */
#define PAGE_HEADER_PAGE_ID_OFFSET        8U

/* uint16_t */
#define PAGE_HEADER_CELL_COUNT_OFFSET     12U

/* uint16_t */
#define PAGE_HEADER_FREE_START_OFFSET     14U

/* uint16_t */
#define PAGE_HEADER_FREE_END_OFFSET       16U

/*
 * Bytes 18-19 are currently reserved.
 */

/* uint32_t */
#define PAGE_HEADER_NEXT_PAGE_OFFSET      20U

/* uint32_t */
#define PAGE_HEADER_PREV_PAGE_OFFSET      24U

/* uint32_t */
#define PAGE_HEADER_CHECKSUM_OFFSET       28U

#endif