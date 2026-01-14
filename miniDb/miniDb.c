#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include "miniDb/miniDb.h"

void prepare_db_dir(char* db_name)
{
    char cwd[1024];
    getcwd(cwd, 1024);
    printf("Dir: %s", cwd);
    int path = strcspn(cwd,"/build");
    char newPath[1024];
    strlcpy(newPath,cwd,path);

    printf("New path to be saved %s with length %d", newPath, path);
}
bool isDbAvailable(char *db_name)
{
    char db_with_ext[MAX_DB_NAME_SIZE];
    strncpy(db_with_ext, db_name, MAX_DB_NAME_SIZE);
    strcat(db_with_ext,".db");
    db_with_ext[MAX_DB_NAME_SIZE-1] = '\0';

    FILE *db = fopen(db_with_ext, "r");
    // if(access(db_with_ext, F_OK) != 0)
    // {
    //     return false;
    // }

    if(!db)
    {
        return false;
    }
    return true;
}

bool createFile(char *db_name)
{
    prepare_db_dir(db_name);
    char db_with_ext[MAX_DB_NAME_SIZE];
    strncpy(db_with_ext, db_name, MAX_DB_NAME_SIZE);
    strcat(db_with_ext,".db");
    db_with_ext[MAX_DB_NAME_SIZE-1] = '\0';

    printf("creating db %s", db_with_ext);

    FILE *db = fopen(db_with_ext, "w");

    if(!db)
    {
        return false;
    }
    fwrite("MiniDb v1.0",1,12,db);
    fflush(db);
    
    return true;
}

FILE* openFile(char *db_name)
{
    char db_with_ext[MAX_DB_NAME_SIZE];
    strncpy(db_with_ext, db_name, MAX_DB_NAME_SIZE);
    strcat(db_with_ext,".db");
    db_with_ext[MAX_DB_NAME_SIZE-1] = '\0';

    printf("creating db %s", db_with_ext);

    FILE *db = fopen(db_with_ext, "a+b");

    if(!db)
    {
        return NULL;
    }

    return db;
}
// size_t add_new_kv(char *key, char *val)
// {

// }

// char* get_value(char *key)
// {

// }

// char* get_all()
// {

// }

// size_t delete_key(char *key)
// {

// }