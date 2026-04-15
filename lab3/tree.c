#include "tree.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


Node* create_number_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->type = NODE_NUMBER;
    node->value = value;
    node->name[0] = '\0';
    node->op = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* create_ident_node(char* name) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->type = NODE_IDENT;
    node->value = 0;
    strncpy(node->name, name, 31);
    node->name[31] = '\0';
    node->op = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* create_operator_node(char op, Node* left, Node* right) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->type = NODE_OPERATOR;
    node->value = 0;
    node->name[0] = '\0';
    node->op = op;
    node->left = left;
    node->right = right;
    return node;
}

void print_tree(Node* root, int level) {
    if (root == NULL) return;
    print_tree(root->right, level + 1);
    
    for (int i=0; i < level; i++) printf("    ");

    if (root->type == NODE_NUMBER) {
        printf("%d\n", root->value);
    } else if (root->type == NODE_IDENT) {
        printf("%s\n", root->name);
    } else {
        printf("%c\n", root->op);
    }

    print_tree(root->left, level + 1);
}

void free_tree(Node* root) {
    if (root == NULL) return;
    free_tree(root->right);
    free_tree(root->left);
    free(root);
}

void print_expression(Node* root) {
    if (root == NULL) {
        return;
    }

    if (root->type == NODE_NUMBER) {
        printf("%d", root->value);
        return;
    }

    if (root->type == NODE_IDENT) {
        printf("%s", root->name);
        return;
    }

    if (root->op == '~') {
        printf("(-");
        print_expression(root->left);
        printf(")");
        return;
    }

    printf("(");
    print_expression(root->left);
    printf(" %c ", root->op);
    print_expression(root->right);
    printf(")");
}

Node* clone_tree(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    if (root->type == NODE_NUMBER) {
        return create_number_node(root->value);
    }

    if (root->type == NODE_IDENT) {
        return create_ident_node(root->name);
    }

    return create_operator_node(
        root->op,
        clone_tree(root->left),
        clone_tree(root->right)
    );
}

int trees_equal(Node* a, Node* b) {
    if ((a == NULL) && (b == NULL)) {
        return 1;
    }
    if ((a == NULL) || (b == NULL)) {
        return 0;
    }
    if (a->type != b->type) {
        return 0;
    }
    if (a->type == NODE_NUMBER) {
        return a->value == b->value;
    }
    if (a->type == NODE_IDENT) {
        return strcmp(a->name, b->name) == 0;
    }
    if (a->op != b->op) {
        return 0;
    }
    return trees_equal(a->left, b->left) && trees_equal(a->right, b->right);
}