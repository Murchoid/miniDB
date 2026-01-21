# MiniDb Documentation

## Overview

This document describes the Doxygen documentation setup and structure for the MiniDb project - a hobby database implementation in C.

## Documentation Setup

### Doxygen Configuration

The `Doxyfile` has been configured with the following key settings:

| Setting | Value | Description |
|---------|-------|-------------|
| `PROJECT_NAME` | "MiniDb" | Project identifier |
| `PROJECT_BRIEF` | "A hobby project of a database in C" | Brief project description |
| `OUTPUT_DIRECTORY` | "./docs" | Documentation output location |
| `INPUT` | "." | Search root directory (current directory) |
| `RECURSIVE` | YES | Search subdirectories for source files |
| `EXTRACT_ALL` | YES | Document all entities including undocumented ones |
| `FILE_PATTERNS` | *.c, *.h (and others) | File types to document |
| `CREATE_SUBDIRS` | YES | Organize output in subdirectories |
| `GENERATE_HTML` | YES | Generate HTML documentation |
| `GENERATE_LATEX` | YES | Generate LaTeX/PDF documentation |

### Generating Documentation

To regenerate the documentation after making code changes:

```bash
cd /home/murchoid/Desktop/Dev/C-projects/MiniDb
doxygen Doxyfile
```

The documentation will be generated in the `docs/` directory:
- **HTML documentation**: `docs/html/index.html` (open in a web browser)
- **LaTeX documentation**: `docs/latex/refman.pdf` (requires LaTeX tools)

## Project Structure

The MiniDb project consists of the following modules:

### 1. Core Database Module (`miniDb/`)

**Files**: `miniDb.h`, `miniDb.c`

**Responsibilities**:
- Database file management
- Directory preparation
- File creation and opening operations

**Key Functions**:
- `prepare_db_dir()` - Initialize database directory structure
- `isDbAvailable()` - Check if a database file exists
- `createFile()` - Create a new database file
- `openFile()` - Open an existing database file

### 2. Parser Module (`parser/`)

**Files**: `parser.h`, `parser.c`

**Responsibilities**:
- Command parsing
- Statement evaluation
- SQL-like command processing

**Key Functions**:
- `parse_and_eval_statement()` - Parse and execute user commands

### 3. Tokenizer Module (`tokenizer/`)

**Files**: `tokenizer.h`, `tokenizer.c`

**Responsibilities**:
- Lexical analysis
- Command tokenization
- Token type identification

**Key Types**:
- `TokenType` enum - Defines token categories
- `Token` struct - Individual token representation
- `TokenBuffer` struct - Dynamic token storage

### 4. String Buffer & Interning Module (`sb/`)

**Files**: `sb.h`, `sb.c`, `xxH64.h`, `xxH64.c`

**Responsibilities**:
- Dynamic string buffer management
- String interning (unique string optimization)
- Hash-based string lookup

**Key Structures**:
- `SBHeader` - Buffer metadata
- `InternedEntry` - Interned string entry
- `InternBucket` - Hash table bucket

**Key Macros**:
- `sb_len()` - Get buffer length
- `sb_cap()` - Get buffer capacity
- `sb_push()` - Append character to buffer
- `sb_free()` - Deallocate buffer
- `sb_clear()` - Clear buffer contents

### 5. Main Application (`main.c`)

**Responsibilities**:
- Entry point
- REPL (Read-Eval-Print Loop) implementation
- User interaction

**Key Functions**:
- `main()` - Program entry point
- `repl()` - Interactive shell loop
- `createDb()` - Database creation wrapper
- `check_db()` - Validate database commands

## Documentation Standards

The project uses Doxygen-style documentation comments with the following conventions:

### File Documentation

Each file starts with:
```c
/**
 * @file filename.h
 * @brief One-line description
 * @author MiniDb Project
 * @version 1.0
 * 
 * Detailed description of the file's purpose and functionality.
 */
```

### Function Documentation

Functions are documented with:
```c
/**
 * @brief Brief description of function
 * 
 * Detailed explanation of what the function does,
 * including algorithm details if relevant.
 * 
 * @param param1 Description of first parameter
 * @param param2 Description of second parameter
 * @return Description of return value
 * 
 * @see related_function
 * @note Any important notes about usage
 */
void function_name(int param1, char *param2);
```

### Typedef & Struct Documentation

Structures and types use field documentation:
```c
/**
 * @brief Structure description
 * 
 * Detailed explanation of purpose and usage.
 */
typedef struct {
    int field1;     /**< Description of field1 */
    char *field2;   /**< Description of field2 */
} StructName;
```

### Macro Documentation

Macros include parameter and behavior documentation:
```c
/**
 * @brief Macro description
 * 
 * Detailed explanation.
 * 
 * @param param Parameter description
 * @return Return value description
 */
#define MACRO_NAME(param) /* implementation */
```

## Accessing Documentation

### HTML Documentation

Open the generated HTML documentation in a web browser:

```bash
open docs/html/index.html          # macOS
xdg-open docs/html/index.html      # Linux
start docs/html/index.html         # Windows
```

The HTML documentation includes:
- Files list and organization
- Function and data structure reference
- Dependency graphs
- Cross-references and relationships

### Key Navigation Elements

- **Files**: Complete list of source files with descriptions
- **Classes/Structs**: Data structure definitions and members
- **Functions**: All function signatures, parameters, and descriptions
- **Modules**: Grouped documentation by functionality
- **Graphs**: Visual representation of dependencies and relationships

## Future Documentation Tasks

The following areas could be expanded with more detailed documentation:

1. **Implementation Files** (`*.c`)
   - Add detailed function implementation comments
   - Document internal helper functions
   - Explain algorithms and data structures

2. **Architecture Guide**
   - Create a high-level architecture document
   - Explain module interactions
   - Document design decisions

3. **API Reference**
   - Create quick reference guide
   - Provide code examples
   - Document error handling

4. **Build & Configuration**
   - Document CMake configuration
   - Explain compiler flags
   - Setup instructions

## Doxygen Features Used

- **@file, @brief, @author, @version** - File metadata
- **@param, @return** - Parameter and return documentation
- **@see, @note, @warning** - Cross-references and notes
- **@private** - Mark internal implementation details
- **Dependency graphs** - Visual representation of relationships
- **Auto-generated index** - Searchable documentation
- **HTML and LaTeX output** - Multiple format support

## Maintenance

When adding new code:

1. Always include a file header with `@file` tag
2. Document all public functions with `@brief`, `@param`, and `@return`
3. Document complex structures with field descriptions
4. Use `@see` for related functions
5. Regenerate documentation with `doxygen Doxyfile`
6. Review HTML output to ensure clarity

## Configuration File Location

The Doxygen configuration file is located at:
```
/home/murchoid/Desktop/Dev/C-projects/MiniDb/Doxyfile
```

To modify documentation generation settings, edit this file and regenerate documentation.

---

**Documentation Last Updated**: January 21, 2026  
**Doxygen Version Used**: 1.9.8
