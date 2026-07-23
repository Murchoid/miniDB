#include <string.h>
#include "./page.h"
#include "./page_layout.h"
#include "../common/endian.h"

void page_init(
    Page *page,
    PageId page_id,
    PageType type)
{
    if (page == NULL)
    {
        return;
    }
    PageHeader page_header;
    page_header.cell_count = 0;
    page_header.checksum = 0;
    page_header.flags = PAGE_FLAG_NONE;
    page_header.free_start = MINIDB_PAGE_HEADER_SIZE;
    page_header.free_end = MINIDB_PAGE_SIZE;
    page_header.magic = MINIDB_PAGE_MAGIC;
    page_header.next_page_id = INVALID_PAGE_ID;
    page_header.prev_page_id = INVALID_PAGE_ID;
    page_header.page_id = page_id;
    page_header.type = type;
    page_header.version = MINIDB_PAGE_VERSION;

    page_write_header(page, &page_header);
}

int page_read_header(
    const Page *page,
    PageHeader *header_out)
{
    if (page == NULL || header_out == NULL)
    {
        return -1;
    }

    header_out->magic = decode_u32(page->data + PAGE_HEADER_MAGIC_OFFSET);
    header_out->version = decode_u16(page->data + PAGE_HEADER_VERSION_OFFSET);
    header_out->type = page->data[PAGE_HEADER_TYPE_OFFSET];
    header_out->flags = page->data[PAGE_HEADER_FLAGS_OFFSET];
    header_out->page_id = decode_u32(page->data + PAGE_HEADER_PAGE_ID_OFFSET);
    header_out->cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);
    header_out->free_start = decode_u16(page->data + PAGE_HEADER_FREE_START_OFFSET);
    header_out->free_end = decode_u16(page->data + PAGE_HEADER_FREE_END_OFFSET);
    header_out->next_page_id = decode_u32(page->data + PAGE_HEADER_NEXT_PAGE_OFFSET);
    header_out->prev_page_id = decode_u32(page->data + PAGE_HEADER_PREV_PAGE_OFFSET);
    header_out->checksum = decode_u32(page->data + PAGE_HEADER_CHECKSUM_OFFSET);

    return 0;
}

int page_write_header(
    Page *page,
    const PageHeader *header)
{
    if (page == NULL || header == NULL)
    {
        return -1;
    }

    encode_u32(page->data + PAGE_HEADER_MAGIC_OFFSET, header->magic);
    encode_u16(page->data + PAGE_HEADER_VERSION_OFFSET, header->version);
    page->data[PAGE_HEADER_TYPE_OFFSET] = header->type;
    page->data[PAGE_HEADER_FLAGS_OFFSET] = header->flags;
    encode_u32(page->data + PAGE_HEADER_PAGE_ID_OFFSET, header->page_id);
    encode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET, header->cell_count);
    encode_u16(page->data + PAGE_HEADER_FREE_START_OFFSET, header->free_start);
    encode_u16(page->data + PAGE_HEADER_FREE_END_OFFSET, header->free_end);
    encode_u32(page->data + PAGE_HEADER_NEXT_PAGE_OFFSET, header->next_page_id);
    encode_u32(page->data + PAGE_HEADER_PREV_PAGE_OFFSET, header->prev_page_id);
    encode_u32(page->data + PAGE_HEADER_CHECKSUM_OFFSET, header->checksum);

    return 0;
}

bool page_is_valid(const Page *page)
{
    // free_start = MINIDB_PAGE_HEADER_SIZE
    // free_start <= free_end
    // free_end <= MINIDB_PAGE_SIZE
    // cell_count matches slot-directory size
    // type is a recognized PageType
    if (page == NULL)
    {
        return false;
    }
    uint32_t magic = decode_u32(page->data + PAGE_HEADER_MAGIC_OFFSET);
    uint16_t version = decode_u16(page->data + PAGE_HEADER_VERSION_OFFSET);
    uint8_t type = page->data[PAGE_HEADER_TYPE_OFFSET];
    uint16_t free_start = decode_u16(page->data + PAGE_HEADER_FREE_START_OFFSET);
    uint16_t free_end = decode_u16(page->data + PAGE_HEADER_FREE_END_OFFSET);
    uint16_t cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);
    uint16_t expected_free_start = MINIDB_PAGE_HEADER_SIZE + cell_count * MINIDB_SLOT_SIZE;
    if (magic == MINIDB_PAGE_MAGIC &&
        version == MINIDB_PAGE_VERSION &&
        free_start == expected_free_start &&
        free_start <= free_end &&
        free_end <= MINIDB_PAGE_SIZE &&
        (type == PAGE_TYPE_FREE || type == PAGE_TYPE_INTERNAL || type == PAGE_TYPE_LEAF || type == PAGE_TYPE_META))
    {
        return true;
    }

    return false;
}

size_t page_contiguous_free_space(const Page *page)
{
    if (page == NULL)
    {
        return 0;
    }

    uint16_t free_start = decode_u16(page->data + PAGE_HEADER_FREE_START_OFFSET);
    uint16_t free_end = decode_u16(page->data + PAGE_HEADER_FREE_END_OFFSET);

    if (free_start > free_end)
    {
        return 0;
    }

    return free_end - free_start;
}

int page_get_slot(
    const Page *page,
    CellCount slot_index,
    PageOffset *cell_offset_out)
{
    if (page == NULL || cell_offset_out == NULL)
    {
        return -1;
    }
    uint16_t cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);

    if (slot_index >= cell_count)
    {
        return -1;
    }
    uint16_t slot_offset = MINIDB_PAGE_HEADER_SIZE + slot_index * MINIDB_SLOT_SIZE;
    *cell_offset_out = decode_u16(page->data + slot_offset);

    return 0;
}

int page_set_slot(
    Page *page,
    CellCount slot_index,
    PageOffset cell_offset)
{
    if (page == NULL)
    {
        return -1;
    }

    uint16_t free_end = decode_u16(page->data + PAGE_HEADER_FREE_END_OFFSET);
    uint16_t cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);

    if (slot_index >= cell_count)
    {
        return -1;
    }
    if (cell_offset < free_end || cell_offset >= MINIDB_PAGE_SIZE)
    {
        return -1;
    }
    uint16_t slot_offset = MINIDB_PAGE_HEADER_SIZE + slot_index * MINIDB_SLOT_SIZE;
    encode_u16(page->data + slot_offset, cell_offset);

    return 0;
}

bool page_can_fit(
    const Page *page,
    size_t serialized_cell_size)
{
    if (page == NULL)
    {
        return false;
    }

    return page_contiguous_free_space(page) >= serialized_cell_size + MINIDB_SLOT_SIZE;
}

int page_insert_cell(
    Page *page,
    CellCount slot_index,
    const uint8_t *cell_data,
    size_t cell_size)
{
    if (page == NULL || !page_is_valid(page) || (cell_data == NULL && cell_size > 0))
    {
        return -1;
    }

    if (!page_can_fit(page, cell_size))
    {
        return -1;
    }

    PageHeader this_header;
    int read_header = page_read_header(page, &this_header);
    if (read_header == -1)
    {
        return -1;
    }

    if (slot_index > this_header.cell_count)
    {
        return -1;
    }

    if (slot_index < this_header.cell_count)
    {
        // 0,1,2,3
        // insert to 1
        // 0,1(new),2(1),3(2),4(3)
        PageOffset this_cell_offset;
        for (int i = this_header.cell_count - 1; i >= slot_index; i--)
        {
            int got_page = page_get_slot(page, i, &this_cell_offset);
            if (got_page == -1)
            {
                return -1;
            }

            // update slot (move to right)
            uint16_t slot_offset = MINIDB_PAGE_HEADER_SIZE + (i + 1) * MINIDB_SLOT_SIZE;
            encode_u16(page->data + slot_offset, this_cell_offset);
        }
    }
    uint16_t cell_offset = this_header.free_end - cell_size;
    this_header.free_start += MINIDB_SLOT_SIZE;
    this_header.free_end = cell_offset;
    this_header.cell_count++;
    int write_header = page_write_header(page, &this_header);
    if (write_header == -1)
    {
        return -1;
    }

    // set slot for newly inserted slot after increamenting the count
    int set_slot = page_set_slot(page, slot_index, cell_offset);
    if (set_slot == -1)
    {
        return -1;
    }

    // write the cell data to page
    if (cell_size > 0)
    {
        memcpy(page->data + cell_offset, cell_data, cell_size);
    }

    return 0;
}

int page_get_cell(
    const Page *page,
    CellCount slot_index,
    const uint8_t **cell_data_out,
    size_t *available_size_out)
{
    if (page == NULL || cell_data_out == NULL || available_size_out == NULL)
    {
        return -1;
    }

    uint16_t cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);
    if (slot_index >= cell_count)
    {
        return -1;
    }

    uint16_t cell_offset;
    int get_slot = page_get_slot(page, slot_index, &cell_offset);
    if (get_slot == -1)
    {
        return -1;
    }

    PageHeader this_header;
    int read_header = page_read_header(page, &this_header);
    if (read_header)
    {
        return -1;
    }
    if (cell_offset < this_header.free_end || cell_offset >= MINIDB_PAGE_SIZE)
    {
        return -1;
    }

    *cell_data_out = page->data + cell_offset;
    *available_size_out = MINIDB_PAGE_SIZE - cell_offset;

    return 0;
}

int page_delete_cell(
    Page *page,
    CellCount slot_index)
{
    if (page == NULL)
    {
        return -1;
    }
    uint16_t cell_count = decode_u16(page->data + PAGE_HEADER_CELL_COUNT_OFFSET);

    if (slot_index >= cell_count)
    {
        return -1;
    }

    PageHeader update_header;
    int read_header = page_read_header(page, &update_header);
    if (read_header == -1)
    {
        return -1;
    }

    // shift the remaining slots ahead of the deleted to the left
    // 0,1,2,3
    // delete 1
    // 0,1(2),2(3)
    for (CellCount i = slot_index + 1; i < cell_count; i++)
    {
        PageOffset this_cell_offset;
        int got_page = page_get_slot(page, i, &this_cell_offset);
        if (got_page == -1)
        {
            return -1;
        }
        int set_page = page_set_slot(page, i - 1, this_cell_offset);
        if (set_page == -1)
        {
            return -1;
        }
    }

    update_header.cell_count--;
    update_header.free_start -= MINIDB_SLOT_SIZE;
    int write_header = page_write_header(page, &update_header);
    if (write_header == -1)
    {
        return -1;
    }

    return 0;
}