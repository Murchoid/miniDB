#include <stdlib.h>
#include "sb.h"
#include "xxH64.h"

#define INTER_BUCKET_COUNT 65536

char *sb_create(size_t cap, size_t elem_size)
{
    SBHeader *h = malloc(sizeof(SBHeader) + cap * elem_size);
    h->cap = cap;
    h->len = 0;

    return h->data;
}

void *sb_grow(void *arr, size_t size_of_elem)
{
    size_t new_cap = arr ? sb_cap(arr) * 2 : 8;
    size_t new_size = sizeof(SBHeader) + new_cap * size_of_elem;

    SBHeader *h;
    if (arr)
    {
        h = realloc(sb_header(arr), new_size);
    }
    else
    {
        h = malloc(new_size);
        h->len = 0;
    }

    h->cap = new_cap;
    return h->data;
}


void init_intern()
{
    internBucketCount = INTER_BUCKET_COUNT;
    internTable = (InternBucket *)sb_create(internBucketCount, sizeof(InternBucket));

    for(int i = 0; i < sb_len(internTable);i++)
    {
        InternBucket b = {0};

        sb_push(internTable, b);
    }

}

char *intern(const char *str)
{
    size_t len = strlen(str);
    uint64_t hash = xxh64(str, len, 0);

    size_t idx = intern_bucket_index(hash);

    InternBucket *bucket = &internTable[idx];

    for (size_t i = 0; i < sb_len(bucket->entries); i++)
    {
        InternedEntry *e = &bucket->entries[i];

        if (e->hash == hash && strcmp(e->str, str) == 0)
        {
            return e->str;
        }
    }

    char *stored = NULL;
    sb_push_str(&stored, str);

    InternedEntry entry = {
        .hash = hash,
        .str = stored};

    sb_push(bucket->entries, entry);

    return stored;
}
