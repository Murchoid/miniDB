#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "parser/parser.h"
#include "miniDb/miniDb.h"

#define MAX_STATEMENT_SIZE 250

size_t createDb(char *db_name)
{
    
    bool isCreated = createFile(db_name);

    if(!isCreated)
    {
        printf("\nError creating database\n");
        return 0;
    }

    return 1;
}


char* check_db(char *cmd)
{
        if (strncmp(cmd, "open ", 5) == 0)
        {
            char *db = cmd + 5;
            if (db)
            {

                bool isAvailable = isDbAvailable(db);
                if (!isAvailable)
                {
                    perror("The databse does not exist create one!\n");
                    return NULL;
                }

               return db;
            }
        }
        else if(strncmp(cmd, "create database ", 16) == 0)
        {
            char *db = cmd + 16;

            if(db)
            {
                char *db_name = malloc(MAX_DB_NAME_SIZE);
                strlcpy(db_name, db, MAX_DB_NAME_SIZE);

                size_t created = createDb(db_name);
                free(db_name);
                if(created == 1)
                {
                    printf("Created database: %s\n", db);
                    return db;
                }
                else
                {
                    return NULL;
                }
            }
        }
        else
        {
            printf("\nUnrecognized statment%s: ", cmd);
            return NULL;
        }
}


void repl()
{
    char db[MAX_DB_NAME_SIZE];

    printf("MiniDb \tv1.0\n\n");
    printf("Open your database file using \'open <db_name>\'\n");
    printf("Create database file using \'create database <db_name>\'\n\n");
    while(true)
    {
        printf("MiniDb>");
        char cmd[MAX_STATEMENT_SIZE];      

        fgets(cmd, MAX_STATEMENT_SIZE, stdin);

        cmd[strcspn(cmd, "\n")] = '\0';
        char *db_name = check_db(cmd);
        if(db_name)
        {
            strlcpy(db, db_name, MAX_DB_NAME_SIZE);
            db[MAX_DB_NAME_SIZE-1] = '\0';
            break;
        }
    }


    while (true)
    {
        printf("%s>", db);

        char cmd[MAX_STATEMENT_SIZE];      
        fgets(cmd, MAX_STATEMENT_SIZE, stdin);
        cmd[strcspn(cmd, "\n")] = '\0';
        parse_and_eval_statement(db, cmd);
    }
}

int main()
{
    repl();
}