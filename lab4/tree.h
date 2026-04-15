#ifndef TREE_H
#define TREE_H

#define RED 1
#define BLACK 0

typedef struct Node {
    char key[7];
    float value;
    int color;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
} Node;

typedef struct {
    Node* root;
} Tree;

Tree* tree_init();
int tree_add(Tree* t, const char* key, float value);
int tree_find(Tree* t, const char* key, float* value);
void tree_print(Tree* t);
void tree_destroy(Tree* t);
int tree_delete(Tree* t, const char* key);

#endif