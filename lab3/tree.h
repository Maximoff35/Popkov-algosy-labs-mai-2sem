#ifndef TREE_H
#define TREE_H

typedef enum {
    NODE_NUMBER,
    NODE_IDENT,
    NODE_OPERATOR
} NodeType;

typedef struct Node {
    NodeType type;
    int value;
    char name[32];
    char op;
    struct Node* left;
    struct Node* right;
} Node;

Node* create_number_node(int value);
Node* create_ident_node(char* name);
Node* create_operator_node(char op, Node* left, Node* right);

void print_tree(Node* root, int level);
void print_expression(Node* root);
void free_tree(Node* root);
Node* clone_tree(Node* root);
int trees_equal(Node* a, Node* b);

#endif