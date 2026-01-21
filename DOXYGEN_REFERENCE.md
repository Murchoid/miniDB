# Doxygen Quick Reference for MiniDb

## Quick Start

**View Documentation**:
```bash
open docs/html/index.html
```

**Regenerate Documentation**:
```bash
doxygen Doxyfile
```

## Common Documentation Patterns

### Simple Function
```c
/**
 * @brief Check if a database exists
 * 
 * @param db_name Name of database to check
 * @return true if database file exists, false otherwise
 */
bool isDbAvailable(char *db_name);
```

### Function with Multiple Parameters
```c
/**
 * @brief Copy string with bounds checking
 * 
 * @param dest Destination buffer
 * @param src Source string
 * @param size Maximum bytes to copy
 * 
 * @note Ensures null termination
 * @see strncpy
 */
void safe_string_copy(char *dest, const char *src, size_t size);
```

### Structure with Multiple Fields
```c
/**
 * @brief Token representation
 * 
 * Contains information about a single token from the input.
 */
typedef struct {
    TokenType type;     /**< Type of this token (keyword, identifier, etc) */
    const char* lexeme; /**< The actual text of the token */
} Token;
```

### Macro Definitions
```c
/**
 * @brief Get the length of a string buffer
 * 
 * @param a String buffer pointer
 * @return Length of buffer, or 0 if NULL
 * 
 * @note Safe to call with NULL pointers
 */
#define sb_len(a) ((a) ? sb_header(a)->len : 0)
```

### Enum Definition
```c
/**
 * @brief SQL command token types
 * 
 * Enumeration of all token types recognized by the parser.
 */
typedef enum {
    TOKEN_EOF,          /**< End of input */
    TOKEN_CREATE,       /**< CREATE keyword */
    TOKEN_OPEN,         /**< OPEN keyword */
    TOKEN_DATABASE,     /**< DATABASE keyword */
    TOKEN_IDENTIFIER,   /**< Database name or identifier */
    TOKEN_UNKNOWN       /**< Unrecognized token */
} TokenType;
```

## Useful Doxygen Tags

| Tag | Usage | Example |
|-----|-------|---------|
| `@file` | File header | `@file parser.h` |
| `@brief` | Short description (one line) | `@brief Parse SQL commands` |
| `@details` or `@detailed` | Extended description | Multi-paragraph explanation |
| `@param` | Function parameter | `@param cmd Input command string` |
| `@return` | Return value | `@return true if successful` |
| `@author` | Code author | `@author MiniDb Project` |
| `@version` | Version info | `@version 1.0` |
| `@see` | Related items | `@see createFile()` |
| `@note` | Important note | `@note Not thread-safe` |
| `@warning` | Warning | `@warning May consume resources` |
| `@private` | Internal implementation | Document private members |
| `@deprecated` | Deprecated item | `@deprecated Use newFunction() instead` |

## Documenting Implementation (.c files)

When documenting implementation files, add context about internal functions:

```c
/**
 * @brief Allocate and initialize a new string buffer
 * 
 * @internal
 * This is an internal implementation function. External code should use
 * sb_create() macro instead.
 * 
 * @param initial_cap Initial capacity in bytes
 * @return Pointer to new string buffer, or NULL on allocation failure
 */
static char* sb_alloc(size_t initial_cap);
```

## Best Practices

1. **Keep it concise** - Brief descriptions should be 1-2 lines
2. **Be specific** - "Parse SQL statement" vs "Parse statement"
3. **Document parameters** - Every parameter needs documentation
4. **Document return values** - Describe all possible return values
5. **Use examples** - For complex functions, consider examples
6. **Cross-reference** - Use `@see` to link related functions
7. **Warning about pitfalls** - Use `@warning` for common mistakes
8. **Update regularly** - Keep docs in sync with code changes

## Documentation Organization

```
docs/
├── html/                    # Generated HTML docs
│   ├── index.html          # Main page
│   ├── files.html          # File list
│   ├── modules.html        # Module organization
│   ├── functions.html      # Function reference
│   └── ...
└── latex/                  # Generated LaTeX/PDF
    ├── refman.tex
    └── refman.pdf
```

## Troubleshooting

**Documentation not updating?**
- Run `doxygen Doxyfile` from project root
- Check that files have proper Doxygen comments
- Enable `EXTRACT_ALL = YES` in Doxyfile

**Missing functions?**
- Ensure functions have Doxygen comments starting with `/**`
- Check that `@brief` is included
- Verify function is in INPUT directories

**Want to hide something?**
- Mark internal functions with `@private` or `@internal`
- Add functions to EXCLUDE list in Doxyfile

## Next Steps

1. Add detailed comments to all `.c` files
2. Create architecture diagrams in documentation
3. Add code examples and use cases
4. Document error handling and edge cases
5. Create a user guide with examples

---

For more information, visit: https://www.doxygen.nl/
