#ifndef MINIDB_H
#define MINIDB_H

#include <stdlib.h>
#include <stdbool.h>
#define MAX_DB_NAME_SIZE 30

void prepare_db_dir(char* db_name);
bool isDbAvailable(char *db_name);
bool createFile(char *db_name);
FILE* openFile(char *db_name);
// size_t add_new_kv(char *key, char *val);
// char* get_value(char *key);
// char* get_all();
// size_t delete_key(char *key);

#endif