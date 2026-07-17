#include "disk.h"
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>

int disk_open(DiskManager *disk, const char *filename)
{
    if (filename == NULL || disk == NULL)
    {
        return -1;
    }
    int fd = open(filename, O_RDWR | O_CREAT, 0644);

    if (fd == -1)
    {
        return -1;
    }

    disk->fd = fd;
    disk->page_size = MINIDB_PAGE_SIZE;
    struct stat st;

    if (fstat(fd, &st) == -1 || st.st_size % disk->page_size != 0)
    {
        close(fd);
        return -1;
    }

    disk->page_count = (uint64_t)st.st_size / disk->page_size;

    return 0;
}

int disk_close(DiskManager *disk)
{

    if (disk == NULL || disk->fd == -1)
    {
        return -1;
    }
    int n = close(disk->fd);
    disk->fd = -1;

    return n == 0 ? 0 : -1;
}

int disk_read_page(DiskManager *disk, PageId page_id, uint8_t *buffer)
{
    if (buffer == NULL || disk == NULL)
    {
        return -1;
    }

    if (page_id >= disk->page_count)
    {
        return -1;
    }
    off_t offset = (off_t)page_id * (off_t)disk->page_size;
    ssize_t n = pread(disk->fd, buffer, disk->page_size, offset);
    
    return n == disk->page_size ? 0 : -1;
}

int disk_write_page(DiskManager *disk, PageId page_id, const uint8_t *buffer)
{
    if (disk == NULL || buffer == NULL)
    {
        return -1;
    }

    if (page_id >= disk->page_count) 
    {
        return -1;
    }

    off_t offset = (off_t)page_id * (off_t)disk->page_size;
    ssize_t n = pwrite(disk->fd, buffer, disk->page_size, offset);

    return n == disk->page_size ? 0 : -1;
}

int disk_allocate_page(DiskManager *disk, PageId *page_id_out)
{
    if (disk == NULL || page_id_out == NULL)
    {
        return -1;
    }

    PageId new_page_id = disk->page_count;

    off_t offset = (off_t)new_page_id * (off_t)disk->page_size;
    void *buffer = calloc(MINIDB_PAGE_SIZE, 1);

    if (buffer == NULL)
    {
        return -1;
    }

    ssize_t n = pwrite(disk->fd, buffer, disk->page_size, offset);
    free(buffer);
    if (n!= disk->page_size)
    {
        return -1;
    }
    *page_id_out = new_page_id;
    disk->page_count++;

    return 0;
}

int disk_sync(DiskManager *disk)
{
    if(disk == NULL || disk->fd == -1) 
    {
        return -1;
    }
    int n = fsync(disk->fd);
    return n == 0 ? 0 : -1;
}