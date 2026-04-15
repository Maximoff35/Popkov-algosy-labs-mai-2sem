#ifndef LEXER_H 
#define LEXER_H 

typedef enum { 
    TOK_NUMBER, 
    TOK_IDENT, 
    TOK_PLUS, 
    TOK_MINUS, 
    TOK_MUL, 
    TOK_DIV, 
    TOK_LPAREN, 
    TOK_RPAREN, 
    TOK_END 
} TokenType; 

typedef struct { 
    TokenType type; 
    char text[32]; 
    int value; 
} Token; 

Token get_next_token(char* input, int* pos);
const char* token_type_to_string(TokenType type);

#endif