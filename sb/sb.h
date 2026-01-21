/**
 * @file sb.h
 * @brief String buffer and string interning utilities
 * @author MiniDb Project
 * @version 1.0
 * 
 * This module provides dynamic string buffer operations and string interning
 * functionality for efficient string management within MiniDb.
 */

#ifndef SB_H
#define SB_H

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>

/**
 * @brief String buffer header structure
 * 
 * Contains metadata for a dynamically allocated string buffer,
 * stored immediately before the actual string data.
 */
typedef struct
{
    size_t len;         /**< Current length of the string */
    size_t cap;         /**< Allocated capacity of the buffer */
    char data[];        /**< Flexible array member for string data */
} SBHeader;

/**
 * @brief Interned string entry
 * 
 * Represents a unique string in the string interning table.
 * Strings are interned to allow fast string comparison using pointer equality.
 */
typedef struct
{
    __uint64_t hash;    /**< Hash value of the string for quick lookup */
    char *str;          /**< Pointer to the interned string */
} InternedEntry;

/**
 * @brief Hash table bucket for interned strings
 * 
 * A bucket in the string interning hash table containing entries for strings
 * that hash to the same value.
 */
typedef struct
{
    InternedEntry *entries;  /**< Dynamic array of interned entries */
}InternBucket;

/**
 * @brief Global interning table
 * @private
 */
static InternBucket *internTable;

/**
 * @brief Number of buckets in the interning table
 * @private
 */
static size_t internBucketCount;

/**
 * @brief Get the header of a string buffer
 * 
 * @param a The string buffer pointer
 * @return Pointer to the SBHeader structure
 * @private
 */
#define sb_header(a) \
    ((SBHeader *)((char *)(a) - sizeof(SBHeader)))

/**
 * @brief Get the capacity of a string buffer
 * 
 * @param a The string buffer pointer (can be NULL)
 * @return The capacity in bytes, or 0 if buffer is NULL
 */
#define sb_cap(a) \
    ((a) ? sb_header(a)->cap : 0)

/**
 * @brief Get the length of a string buffer
 * 
 * @param a The string buffer pointer (can be NULL)
 * @return The current length in bytes, or 0 if buffer is NULL
 */
#define sb_len(a) \
    ((a) ? sb_header(a)->len : 0)

/**
 * @brief Push a value to a string buffer
 * 
 * Appends a single character to the string buffer, growing it if necessary.
 * 
 * @param a The string buffer pointer (lvalue)
 * @param v The character value to append
 */
#define sb_push(a, v)                         \
    do                                        \
    {                                         \
        if (sb_len(a) == sb_cap(a))           \
        {                                     \
            (a) = sb_grow((a), sizeof(*(a))); \
        }                                     \
        (a)[sb_header(a)->len++] = v;         \
    } while (0)

/**
 * @brief Free a string buffer
 * 
 * Deallocates the string buffer and sets the pointer to NULL.
 * Safe to call on NULL pointers.
 * 
 * @param a The string buffer pointer (lvalue)
 */
#define sb_free(a)              \
    do                          \
    {                           \
        if (a)                  \
            free(sb_header(a)); \
        (a)=NULL;                 \
    } while (0)

/**
 * @brief Remove and return the last character from a buffer
 * 
 * @param a The string buffer pointer (must not be empty)
 * @return The last character in the buffer
 * 
 * @note Asserts that buffer length > 0
 */
#define sb_pop(a) \
    (assert(sb_len(a) > 0), (a)[--(sb_header(a))->len])

/**
 * @brief Clear a string buffer without freeing it
 * 
 * Sets the length of the buffer to 0, allowing it to be reused.
 * 
 * @param a The string buffer pointer
 */
#define sb_clear(a)                \
    do                             \
    {                              \
        if (a)                     \
            sb_header(a)->len = 0; \
    } while (0)

/**
 * @brief Get the last character in a buffer
 * 
 * @param a The string buffer pointer (must not be empty)
 * @return The last character in the buffer
 */
#define sb_last(a) \
    ((a)[(sb_len(a)) - 1])

/**
 * @brief Compare two strings for equality
 * 
 * @param s First string
 * @param d Second string
 * @return Result of strcmp(s, d)
 */
#define string_comp(s, d) (strcmp(s,d))

/**
 * @brief Compute the bucket index for a hash value
 * 
 * @param hash The hash value
 * @return The bucket index in the interning table
 * @private
 */
static inline size_t intern_bucket_index(uint64_t hash)
{
    return hash & (internBucketCount - 1);
}

/**
 * @brief Create a new string buffer
 * 
 * Allocates a new string buffer with the specified capacity.
 * 
 * @param cap The initial capacity of the buffer
 * @param elem_size The size of each element (typically 1 for char)
 * @return Pointer to the newly created string buffer
 */
char *sb_create(size_t cap, size_t elem_size);

/**
 * @brief Grow a string buffer
 * 
 * Reallocates the string buffer to increase its capacity.
 * 
 * @param arr The string buffer to grow
 * @param size_of_elem The size of each element
 * @return Pointer to the reallocated string buffer
 */
void *sb_grow(void *arr, size_t size_of_elem);

/**
 * @brief Push a string into a character buffer
 * 
 * Appends all characters of the input string (excluding null terminator)
 * to the character buffer.
 * 
 * @param s Pointer to the character buffer
 * @param text The string to append
 */
static inline void sb_push_str(char **s, const char *text);

/**
 * @brief Intern a string
 * 
 * Returns a pointer to a unique interned copy of the input string.
 * Multiple calls with the same string will return the same pointer.
 * 
 * @param str The string to intern
 * @return Pointer to the interned string
 * 
 * @see init_intern
 */
char *intern(const char *str);

/**
 * @brief Initialize the string interning table
 * 
 * Must be called once before using intern() or other string operations.
 * Sets up the hash table for string interning.
 * 
 * @see intern, free_inter_table
 */
void init_intern();

/**
 * @brief Free the interning table
 * 
 * Deallocates all resources used by the string interning system.
 * Should be called at program shutdown.
 * 
 * @see init_intern
 */
static inline void free_inter_table()
{
    for(int i = 0; i < sb_len(internTable); i++)
    {
        InternBucket *b = &internTable[i];

        for(int j = 0; j< sb_len(b); j++)
        {
            InternedEntry *e = &b->entries[j];
            sb_free(e->str);
        }
        sb_free(b->entries);
    }
    sb_free(internTable);
}

/**
 * @brief Push a string to a character buffer (implementation)
 * 
 * @param s Pointer to the character buffer
 * @param text The string to append
 */
static inline void sb_push_str(char **s, const char *text)
{
    size_t n = strlen(text);

    for (int i = 0; i < n; i++)
    {
        sb_push(*s, text[i]);
    }

    sb_push(*s, '\0');
}

#endif //SB_H