#include "lexer.h"
#include <ctype.h>
#include <string.h>
#include <stdio.h>


void skip_spaces(char* input, int* pos) {
    while ((input[*pos] == ' ') || (input[*pos] == '\t') || (input[*pos] == '\n')) {
        (*pos)++;
    }
}

Token get_next_token(char* input, int* pos) {
    Token token;
    token.text[0] = '\0';
    token.value = 0;

    skip_spaces(input, pos);

    char c = input[*pos];

    if (c == '\0') {
        token.type = TOK_END;
        return token;
    }

    if (isdigit((unsigned char)c)) {
        int i = 0;
        int value = 0;
        while (isdigit((unsigned char)input[*pos])) {
            if (i < 31) {
                token.text[i++] = input[*pos];
            }
            value = value * 10 + (input[*pos] - '0');
            (*pos)++;
        }
        token.text[i] = '\0';
        token.type = TOK_NUMBER;
        token.value = value;
        return token;
    }

    if (isalpha((unsigned char)c)) {
        int i = 0;

        while (isalnum((unsigned char)input[*pos])) {
            if (i < 31) {
                token.text[i++] = input[*pos];
            }
            (*pos)++;
        }

        token.text[i] = '\0';
        token.type = TOK_IDENT;
        return token;
    }

    (*pos)++;

    switch (c) {
        case '+':
            token.type = TOK_PLUS;
            strcpy(token.text, "+");
            return token;
        case '-':
            token.type = TOK_MINUS;
            strcpy(token.text, "-");
            return token;
        case '*':
            token.type = TOK_MUL;
            strcpy(token.text, "*");
            return token;
        case '/':
            token.type = TOK_DIV;
            strcpy(token.text, "/");
            return token;
        case '(':
            token.type = TOK_LPAREN;
            strcpy(token.text, "(");
            return token;
        case ')':
            token.type = TOK_RPAREN;
            strcpy(token.text, ")");
            return token;
        default:
            printf("Error: unknown character '%c'\n", c);
            token.type = TOK_END;
            return token;
    }
}



const char* token_type_to_string(TokenType type) {
    switch (type) {
        case TOK_NUMBER: return "TOK_NUMBER";
        case TOK_IDENT: return "TOK_IDENT";
        case TOK_PLUS: return "TOK_PLUS";
        case TOK_MINUS: return "TOK_MINUS";
        case TOK_MUL: return "TOK_MUL";
        case TOK_DIV: return "TOK_DIV";
        case TOK_LPAREN: return "TOK_LPAREN";
        case TOK_RPAREN: return "TOK_RPAREN";
        case TOK_END: return "TOK_END";
        default: return "UNKNOWN";
    }
}