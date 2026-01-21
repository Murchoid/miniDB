/**
 * @file miniDb.h
 * @brief Core database file management module
 * @author MiniDb Project
 * @version 1.0
 * 
 * This module provides the core functionality for managing MiniDb database files,
 * including directory preparation, file creation, and file operations.
 */

#ifndef MINIDB_H
#define MINIDB_H

#include <stdlib.h>
#include <stdbool.h>

/**
 * @brief Maximum length for database names
 * 
 * Defines the maximum number of characters allowed for a database name,
 * including space for the .db extension.
 */
#define MAX_DB_NAME_SIZE 30

/**
 * @brief Prepare the database directory structure
 * 
 * Initializes the necessary directory structure for storing database files.
 * This function determines the correct path for database storage and sets up
 * any required directories.
 * 
 * @param db_name The name of the database to prepare
 * 
 * @see createFile, openFile
 */
void prepare_db_dir(char* db_name);

/**
 * @brief Check if a database file exists
 * 
 * Determines whether a database file with the given name is available
 * in the current database directory.
 * 
 * @param db_name The name of the database to check (without .db extension)
 * @return true if the database file exists and is readable
 * @return false if the database file does not exist or cannot be accessed
 * 
 * @see createFile
 */
bool isDbAvailable(char *db_name);

/**
 * @brief Create a new database file
 * 
 * Creates a new database file with the specified name. Initializes the file
 * with the MiniDb header. The .db extension is automatically appended to the
 * database name.
 * 
 * @param db_name The name of the database to create (without .db extension)
 * @return true if the file was successfully created
 * @return false if the file creation failed
 * 
 * @see openFile, isDbAvailable
 */
bool createFile(char *db_name);

/**
 * @brief Open an existing database file
 * 
 * Opens a database file for reading and appending. Returns a file pointer
 * that can be used for reading or writing data to the database.
 * 
 * @param db_name The name of the database to open (without .db extension)
 * @return FILE* pointer to the opened database file
 * @return NULL if the file could not be opened
 * 
 * @note The caller is responsible for closing the returned FILE pointer
 * @see createFile, isDbAvailable
 */
FILE* openFile(char *db_name);

/* TODO: Key-Value Operations (planned for future implementation)
 * size_t add_new_kv(char *key, char *val);
 * char* get_value(char *key);
 * char* get_all();
 * size_t delete_key(char *key);
 */

#endif