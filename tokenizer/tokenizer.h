/**
 * @file tokenizer.h
 * @brief Lexical tokenization module
 * @author MiniDb Project
 * @version 1.0
 * 
 * This module provides lexical analysis functionality for tokenizing input
 * strings into discrete tokens for parsing and command evaluation.
 */

#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stdlib.h>

/**
 * @brief Token type enumeration
 * 
 * Defines all possible token types that can be produced by the tokenizer.
 */
typedef enum {
    TOKEN_EOF,              /**< End of file marker */
    TOKEN_CREATE,           /**< CREATE keyword */
    TOKEN_OPEN,             /**< OPEN keyword */
    TOKEN_SELECT,           /**< SELECT keyword */
    TOKEN_DATABASE,         /**< DATABASE keyword */
    TOKEN_IDENTIFIER,       /**< Identifier (e.g., database name) */
    TOKEN_LITERALSTRING,    /**< Identifier (e.g., database name) */
    TOKEN_END_OF_STATEMENT, /**< Identifier (e.g., database name) */
    TOKEN_UNKNOWN,          /**< Unknown or unrecognized token */
    TOKEN_ERROR             /**< An error */
} TokenType;

/**
 * @brief Individual token structure
 * 
 * Represents a single token with its type and lexeme (actual text).
 */
typedef struct {
    TokenType type;         /**< The type of this token */
    const char* lexeme;     /**< Interned string containing token text */
} Token;

/**
 * @brief Dynamic token buffer structure
 * 
 * A resizable array structure for storing multiple tokens.
 * Used to accumulate tokens during tokenization.
 */
typedef struct {
    Token* data;        /**< Array of tokens */
    size_t len;         /**< Number of tokens currently in buffer */
    size_t cap;         /**< Capacity of the token array */
    char *source;       /**< The source part of the token, can be good for error handling */
} TokenBuffer;


/** For the lexer's purposes */

typedef struct
{
    int index;
    int col;
    int row;
    int start;
    int end;
    int file_length;
    char* file_source;
    TokenBuffer tokens_buffer;
} Lexer;

#endif //TOKENIZER_H