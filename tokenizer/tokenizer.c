#include <stdbool.h>
#include "tokenizer.h"
#include "sb.h"

Lexer *lexer = NULL;

Lexer *initialize_lexer(char *cmd)
{
    char *source = sb_create(strlen(cmd), sizeof(char));
    Token *tokens = sb_create(8, sizeof(Token));
    TokenBuffer *token_buffer = sb_create(8, sizeof(TokenBuffer));
    token_buffer->cap = 8;
    token_buffer->data = tokens;
    token_buffer->len = 0;
    token_buffer->source = (char *)sb_create(8, sizeof(char));

    Lexer lexer = {
        .col = 0,
        .row = 0,
        .end = 0,
        .file_source = source,
        .file_length = sb_len(source),
        .index = 0,
        .start = 0,
        .tokens_buffer = token_buffer,
    };

    Lexer *lex = sb_create(sizeof(lexer), sizeof(Lexer));

    return lex;
}

bool is_end()
{
    return lexer->index >= lexer->file_length;
}

char peek(int lookahead)
{
    int index = lexer->index;
    if ((index + lookahead) >= lexer->file_length)
    {
        return '\0';
    }

    return lexer->file_source[index + lookahead];
}

char consume()
{
    return lexer->file_source[lexer->index++];
}

bool match_keyword(char *str1, char *str2)
{
    return strcasecmp(str1, str2);
}

void make_identifier()
{
    char *buff = NULL;

    while(is_alphanumeric())
    {
        buff += consume();
    }

    add_keyword(buff);
}


bool match_token(char token, int lookahead)
{
    return is_token(token, lookahead);
}


void update_token_buffer()
{
    lexer->tokens_buffer.len++;
}

void add_token(char *buff, TokenType token_type)
{
    char *token = intern(buff);
    Token thisToken = {
        .lexeme = token,
        .type = token_type,
    };


    sb_push(lexer->tokens_buffer.data, thisToken);
    update_token_buffer();
}

bool is_token(char token, int lookahead)
{
    if (peek(0) == token)
    {
        return true;
    }

    return false;
}

void add_keyword(char *buff)
{
    if (match_keyword(buff, "SELECT"))
    {
        add_token(buff, TOKEN_SELECT);
    }
    else if (match_keyword(buff, "CREATE"))
    {
        add_token(buff, TOKEN_CREATE);
    }
    else if (match_keyword(buff, "OPEN"))
    {
        add_token(buff, TOKEN_OPEN);
    }
    else
    {
        add_token(buff, TOKEN_IDENTIFIER);
    }
}

bool is_number()
{
    char token = peek(0);

    if (token >= 0 && token <= 9)
    {
        return true;
    }
    return false;
}

bool is_alpha()
{
    char token = peek(0);

    if ((token >= 'a' && token <= 'z') || (token >= 'a' && token <= 'z'))
    {
        return true;
    }

    return false;
}

bool is_alphanumeric()
{
    return is_alpha() || is_number();
}

void make_string()
{
    bool error = false;
    consume();
    char *buff;

    while (!match_token('\"', 0))
    {
        if (is_end())
        {
            error = true;
            break;
        }
        buff += consume();
    }

    if (error)
    {
        add_token(buff, TOKEN_ERROR);
    }
    else
    {
        consume();
        add_token(buff, TOKEN_LITERALSTRING);
    }
}

void scan_token()
{
    char token = peek(0);

    switch (token)
    {
    case 'a':
    case 'b':
    case 'c':
    case 'd':
    case 'e':
    case 'f':
    case 'g':
    case 'h':
    case 'i':
    case 'j':
    case 'k':
    case 'l':
    case 'm':
    case 'n':
    case 'o':
    case 'p':
    case 'q':
    case 'r':
    case 's':
    case 't':
    case 'u':
    case 'v':
    case 'w':
    case 'x':
    case 'y':
    case 'z':
    case 'A':
    case 'B':
    case 'C':
    case 'D':
    case 'E':
    case 'F':
    case 'G':
    case 'H':
    case 'I':
    case 'J':
    case 'K':
    case 'L':
    case 'M':
    case 'N':
    case 'O':
    case 'P':
    case 'Q':
    case 'R':
    case 'S':
    case 'T':
    case 'U':
    case 'V':
    case 'W':
    case 'X':
    case 'Y':
    case 'Z':
    case '_':
        make_identifier();
        break;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
        make_number();
        break;
    case '\"':
        make_string();
        break;
    case ';':
        add_token(";", TOKEN_END_OF_STATEMENT);
        break;
    default:
        consume();
        break;
    }
}

Token *scan_tokens()
{
    while(!is_end())
    {
        scan_token();
    }

    add_token("eof", TOKEN_EOF);

    return lexer->tokens_buffer.data;
}