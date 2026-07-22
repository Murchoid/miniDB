#include "./storage.h"

int storage_open(StorageEngine *engine, const char *filename)
{
    if(engine == NULL || filename == NULL)
    {
        return -1;
    }
    engine->root_page_id=INVALID_PAGE_ID; //for now
    
    int is_disk_open = disk_open(&engine->disk, filename);
    if(is_disk_open == -1) 
    {
        engine->is_open = 0;
        return -1; //fialed to open disk
    }
    engine->is_open = 1;

    return 0;
}

// int storage_put(
//      StorageEngine *engine,
//     const void *key,
//     size_t key_size,
//     const void *value,
//     size_t value_size
// )
// {
//     if(engine == NULL || key == NULL || value == NULL)
//     {
//         return -1;
//     }

//     if(engine->is_open == -1)
//     {
//         return -1;
//     }

//     disk
// }

int storage_close(StorageEngine *engine)
{
    if(engine == NULL)
    {
        return -1;
    }

    if(engine->is_open == 0)
    {
        return -1;
    }

    int is_flushed = disk_sync(&engine->disk);

    if(is_flushed == -1) 
    {
        return -1;
    }

    int is_closed = disk_close(&engine->disk);

    if(is_closed == -1)
    {
        return -1;
    }

    engine->is_open = 0;
    return 0;
}