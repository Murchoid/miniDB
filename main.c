/**
 * @file main.c
 * @brief MiniDb interactive shell and main entry point
 * @author MiniDb Project
 * @version 1.0
 * 
 * This is the main entry point for the MiniDb application. It implements
 * a REPL (Read-Eval-Print Loop) for interactive database management and
 * command execution.
 */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "parser/parser.h"
#include "miniDb/miniDb.h"

/**
 * @brief Maximum length for user command input
 * 
 * Defines the maximum number of characters that can be entered in a single
 * command at the MiniDb prompt.
 */
#define MAX_STATEMENT_SIZE 250

/**
 * @brief Create a new database file
 * 
 * Wrapper function that creates a database file with the specified name.
 * 
 * @param db_name The name of the database to create
 * @return 1 if the database was successfully created
 * @return 0 if creation failed
 * 
 * @see createFile
 */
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

/**
 * @brief Parse and validate database commands from user input
 * 
 * Processes user commands at the main prompt, supporting CREATE DATABASE
 * and OPEN commands. Validates that specified databases exist before returning.
 * 
 * @param cmd The command string to parse
 * @return Pointer to the database name if successful
 * @return NULL if the command is invalid or fails to execute
 * 
 * @note Prints error messages to stderr/stdout if validation fails
 */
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

/**
 * @brief Interactive REPL (Read-Eval-Print Loop)
 * 
 * Runs the main interactive shell for MiniDb. First prompts the user to open
 * or create a database, then enters the database command loop where SQL-like
 * statements can be executed.
 * 
 * This loop continues indefinitely until the user exits the program.
 * 
 * @see check_db, parse_and_eval_statement
 */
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

/**
 * @brief Main entry point
 * 
 * Initializes the MiniDb application and starts the interactive shell.
 * 
 * @return Always returns 0 (unless interrupted)
 */
int main()
{
    repl();
}