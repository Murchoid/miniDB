/**
 * @file parser.h
 * @brief Command parser and statement evaluation module
 * @author MiniDb Project
 * @version 1.0
 * 
 * This module provides command parsing functionality for processing user input
 * and evaluating SQL-like statements for the MiniDb database system.
 */

#ifndef PARSER_H
#define PARSER_H

/**
 * @brief Parse and evaluate a database command
 * 
 * Parses a command string from the user and executes the corresponding
 * database operation. Supports commands such as CREATE DATABASE, OPEN, and
 * other SQL-like statements.
 * 
 * @param db_name The name of the currently active database (NULL if none active)
 * @param cmd The command string to parse and execute
 * 
 * @note The parser will output error messages to stderr if the command
 *       cannot be parsed or executed
 * 
 * @see miniDb.h for database operations
 */
void parse_and_eval_statement(char *db_name, char *cmd);

#endif