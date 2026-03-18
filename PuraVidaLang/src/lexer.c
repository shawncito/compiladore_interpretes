#include "lexer.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static char *copy_text(const char *start, size_t len) {
    char *text = (char *)malloc(len + 1);
    if (!text) {
        return NULL;
    }
    memcpy(text, start, len);
    text[len] = '\0';
    return text;
}

static int is_at_end(const Lexer *lexer) {
    return lexer->current >= lexer->length;
}

static char peek(const Lexer *lexer) {
    if (is_at_end(lexer)) {
        return '\0';
    }
    return lexer->source[lexer->current];
}

static char advance(Lexer *lexer) {
    if (is_at_end(lexer)) {
        return '\0';
    }
    return lexer->source[lexer->current++];
}

static Token make_token(Lexer *lexer, TokenType type, const char *start, size_t len) {
    Token token;
    token.type = type;
    token.lexeme = copy_text(start, len);
    token.line = lexer->line;
    return token;
}

static Token make_simple_token(Lexer *lexer, TokenType type, const char *literal) {
    return make_token(lexer, type, literal, strlen(literal));
}

void lexer_init(Lexer *lexer, const char *source) {
    lexer->source = source;
    lexer->length = strlen(source);
    lexer->current = 0;
    lexer->line = 1;
}

void token_free(Token *token) {
    if (token && token->lexeme) {
        free(token->lexeme);
        token->lexeme = NULL;
    }
}

static void skip_spaces(Lexer *lexer) {
    while (!is_at_end(lexer)) {
        char c = peek(lexer);
        if (c == ' ' || c == '\t' || c == '\r') {
            advance(lexer);
        } else {
            break;
        }
    }
}

static Token identifier_or_keyword(Lexer *lexer, size_t start) {
    while (isalnum((unsigned char)peek(lexer)) || peek(lexer) == '_') {
        advance(lexer);
    }

    size_t len = lexer->current - start;
    const char *text = lexer->source + start;

    if (len == strlen("pura_vida") && strncmp(text, "pura_vida", len) == 0) {
        return make_token(lexer, TOKEN_KEYWORD, text, len);
    }
    if (len == strlen("diay") && strncmp(text, "diay", len) == 0) {
        return make_token(lexer, TOKEN_PRINT, text, len);
    }
    return make_token(lexer, TOKEN_IDENTIFIER, text, len);
}

static Token number_token(Lexer *lexer, size_t start) {
    while (isdigit((unsigned char)peek(lexer))) {
        advance(lexer);
    }
    return make_token(lexer, TOKEN_NUMBER, lexer->source + start, lexer->current - start);
}

static Token string_token(Lexer *lexer) {
    size_t start = lexer->current;

    while (!is_at_end(lexer) && peek(lexer) != '"') {
        if (peek(lexer) == '\n') {
            lexer->line++;
        }
        advance(lexer);
    }

    if (is_at_end(lexer)) {
        return make_simple_token(lexer, TOKEN_ERROR, "Cadena sin cerrar");
    }

    size_t len = lexer->current - start;
    advance(lexer);
    return make_token(lexer, TOKEN_STRING, lexer->source + start, len);
}

static Token comment_token(Lexer *lexer) {
    size_t start = lexer->current;
    while (!is_at_end(lexer) && peek(lexer) != '\n') {
        advance(lexer);
    }
    return make_token(lexer, TOKEN_COMMENT, lexer->source + start, lexer->current - start);
}

Token lexer_next_token(Lexer *lexer) {
    skip_spaces(lexer);

    if (is_at_end(lexer)) {
        return make_simple_token(lexer, TOKEN_EOF, "");
    }

    char c = advance(lexer);

    if (c == '\n') {
        Token token = make_simple_token(lexer, TOKEN_NEWLINE, "\\n");
        lexer->line++;
        return token;
    }

    if (c == '=') {
        return make_simple_token(lexer, TOKEN_EQUALS, "=");
    }

    if (c == '#') {
        return comment_token(lexer);
    }

    if (c == '"') {
        return string_token(lexer);
    }

    if (isalpha((unsigned char)c) || c == '_') {
        return identifier_or_keyword(lexer, lexer->current - 1);
    }

    if (isdigit((unsigned char)c) || (c == '-' && isdigit((unsigned char)peek(lexer)))) {
        if (c == '-') {
            advance(lexer);
        }
        return number_token(lexer, lexer->current - (c == '-' ? 2 : 1));
    }

    return make_simple_token(lexer, TOKEN_ERROR, "Token desconocido");
}
