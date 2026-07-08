#include "./Include.h"

#ifndef STORAGE_ENGINE_H
#define STORAGE_ENGINE_H

typedef struct StorageEngine StorageEngine;

StorageEngine* storage_open(const char* filename);


DBResult storage_put(StorageEngine* engine,
                const void* key,
                size_t key_size,
                const void* value,
                size_t value_size);

DBResult storage_get(StorageEngine* engine,
                const void* key,
                size_t key_size,
                void** value,
                size_t* value_size);

DBResult storage_delete(StorageEngine* engine,
                const void* key,
                size_t key_size);

DBResult storage_close(StorageEngine* engine);

#endif