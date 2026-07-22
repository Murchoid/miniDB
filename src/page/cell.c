#include <string.h>
#include "./cell.h"
#include "../common/endian.h"

size_t leaf_cell_serialized_size(
    uint16_t key_size,
    uint32_t value_size)
{
    return LEAF_CELL_HEADER_SIZE + key_size + value_size;
}

int leaf_cell_encode(
    uint8_t *destination,
    size_t destination_size,
    const LeafCell *cell)
{
    if (destination == NULL)
    {
        return -1;
    }

    if (cell == NULL)
    {
        return -1;
    }

    if (cell->key == NULL && cell->key_size > 0)
    {
        return -1;
    }

    if (cell->value == NULL && cell->value_size > 0)
    {
        return -1;
    }

    size_t required = leaf_cell_serialized_size(cell->key_size, cell->value_size);
    if (required > destination_size)
    {
        return -1;
    }

    // writing the fixed header fields
    destination[LEAF_CELL_TYPE_OFFSET] = CELL_TYPE_LEAF;
    encode_u16(destination + LEAF_CELL_KEY_SIZE_OFFSET, cell->key_size);
    encode_u32(destination + LEAF_CELL_VALUE_SIZE_OFFSET, cell->value_size);

    // The start of variable sized data

    // key offset
    size_t key_offset = LEAF_CELL_HEADER_SIZE;
    if (cell->key_size > 0 && cell->key != NULL)
    {
        memcpy(destination + key_offset, cell->key, cell->key_size);
    }

    // value offset
    size_t value_offset = LEAF_CELL_HEADER_SIZE + cell->key_size;
    if (cell->value_size > 0 && cell->value != NULL)
    {
        memcpy(destination + value_offset, cell->value, cell->value_size);
    }

    return 0;
}

int leaf_cell_decode(
    const uint8_t *source,
    size_t source_size,
    LeafCell *cell_out)
{
    if (source == NULL || source_size < LEAF_CELL_HEADER_SIZE)
    {
        return -1;
    }

    if (cell_out == NULL)
    {
        return -1;
    }

    if (source[LEAF_CELL_TYPE_OFFSET] != CELL_TYPE_LEAF)
    {
        return -1;
    }
    cell_out->key_size = decode_u16(source + LEAF_CELL_KEY_SIZE_OFFSET);
    cell_out->value_size = decode_u32(source + LEAF_CELL_VALUE_SIZE_OFFSET);

    size_t required_size = leaf_cell_serialized_size(cell_out->key_size, cell_out->value_size);
    if (source_size < required_size)
    {
        return -1;
    }

    size_t key_offset = LEAF_CELL_HEADER_SIZE;
    cell_out->key = source + key_offset;

    size_t value_offset = LEAF_CELL_HEADER_SIZE + cell_out->key_size;
    cell_out->value = source + value_offset;

    return 0;
}

size_t internal_cell_serialized_size(uint16_t key_size)
{
    return INTERNAL_CELL_HEADER_SIZE + key_size;
}

int internal_cell_encode(
    uint8_t *destination,
    size_t destination_size,
    const InternalCell *cell)
{
    if (destination == NULL)
    {
        return -1;
    }

    if (cell == NULL)
    {
        return -1;
    }

    size_t required_size = internal_cell_serialized_size(cell->key_size);
    if (destination_size < required_size)
    {
        return -1;
    }

    if (cell->key == NULL && cell->key_size > 0)
    {
        return -1;
    }

    destination[INTERNAL_CELL_TYPE_OFFSET] = CELL_TYPE_INTERNAL;
    encode_u16(destination + INTERNAL_CELL_KEY_SIZE_OFFSET, cell->key_size);
    encode_u32(destination + INTERNAL_CELL_CHILD_PAGE_OFFSET, cell->child_page_id);

    size_t key_offset = INTERNAL_CELL_HEADER_SIZE;
    if (cell->key_size > 0 && cell->key != NULL)
    {
        memcpy(destination + key_offset, cell->key, cell->key_size);
    }

    return 0;
}

int internal_cell_decode(
    const uint8_t *source,
    size_t source_size,
    InternalCell *cell_out)
{
    if (source == NULL || source_size < INTERNAL_CELL_HEADER_SIZE)
    {
        return -1;
    }

    if (cell_out == NULL)
    {
        return -1;
    }

    if (source[INTERNAL_CELL_TYPE_OFFSET] != CELL_TYPE_INTERNAL)
    {
        return -1;
    }
    cell_out->child_page_id = decode_u32(source + INTERNAL_CELL_CHILD_PAGE_OFFSET);
    cell_out->key_size = decode_u16(source + INTERNAL_CELL_KEY_SIZE_OFFSET);
    size_t required_size = internal_cell_serialized_size(cell_out->key_size);
    if (source_size < required_size)
    {
        return -1;
    }

    size_t key_offset = INTERNAL_CELL_HEADER_SIZE;
    cell_out->key = source + key_offset;

    return 0;
}