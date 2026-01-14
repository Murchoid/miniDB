#include <string.h>
#include <stdio.h>
#include "parser.h"
#include "miniDb/miniDb.h"

void parse_and_eval_statement(char *db_name, char *cmd)
{

    FILE *db = openFile(db_name);
    if(!db)
    {
        perror("Couldnt open db file");
        return;
    }

    
    if(strcmp(cmd,"select *") == 0)
    {
        printf("Prints all values");
    }
    else if(strncmp(cmd, "select ", 7) == 0)
    {
        char *key = cmd + 7;

        printf("Prints the value of %s", key);
    }
    else if(strncmp(cmd, "set ", 4) == 0)
    {
        char *kv = cmd + 4;

        char *equal = strchr(kv, '=');

        if(equal)
        {
            equal = '\0';
            char *value = equal + 1;

            printf("Sets key %s with value %s in db", kv, value);

        }
    }
    else if(strncmp(cmd, "delete ", 7) == 0)
    {
        char *key = cmd + 7;

        printf("deletes key %s from db", key);

    }
    else
    {
        printf("\nUnrecognized statement: %s\n", cmd);
    }

}
