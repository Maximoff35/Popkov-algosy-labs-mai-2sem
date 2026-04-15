#include "parser.h"
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>

char* g_input;
int g_pos;
Token g_current_token;

void next_token() {
    g_current_token = get_next_token(g_input, &g_pos);
}

void error(char* message) {
    printf("Parse error: %s\n", message);
    exit(1);
}


Node* parse_expr();
Node* parse_unary();
Node* parse_factor();
Node* parse_term();


Node* parse_factor() {
    Node* node = NULL;

    if (g_current_token.type == TOK_NUMBER) {
        node = create_number_node(g_current_token.value);
        next_token();
        return node;
    }

    if (g_current_token.type == TOK_IDENT) {
        node = create_ident_node(g_current_token.text);
        next_token();
        return node;
    }

    if (g_current_token.type == TOK_LPAREN) {
        next_token();
        node = parse_expr();

        if (g_current_token.type != TOK_RPAREN) {
            error("expected ')'");
        }

        next_token();
        return node;
    }
    error("expected number, identifier, or '('");
    return NULL;
}

Node* parse_unary() {
    if (g_current_token.type == TOK_MINUS) {
        next_token();
        Node* operand = parse_unary();
        return create_operator_node('~', operand, NULL);
    }
    return parse_factor();
}

Node* parse_term() {
    Node* node = parse_unary();

    while ((g_current_token.type == TOK_MUL) || (g_current_token.type == TOK_DIV)) {
        char op;
        if (g_current_token.type == TOK_MUL) {
            op = '*';
        } else {
            op = '/';
        }

        next_token();
        Node* right = parse_unary();
        node = create_operator_node(op, node, right);
    }
    return node;
}

Node* parse_expr() {
    Node* node = parse_term();

    while ((g_current_token.type == TOK_PLUS) || (g_current_token.type == TOK_MINUS)) {
        char op;
        if (g_current_token.type == TOK_PLUS) {
            op = '+';
        } else {
            op = '-';
        }

        next_token();
        Node* right = parse_term();
        node = create_operator_node(op, node, right);
    }
    return node;
}

Node* parse(char* input) {
    g_input = input;
    g_pos = 0;
    next_token();

    Node* root = parse_expr();

    if (g_current_token.type != TOK_END) {
        error("unexpected token after end of expression");
    }
    return root;
}