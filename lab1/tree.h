#ifndef TREE
#define TREE

typedef struct Node {
    int value;
    struct Node* lt;
    struct Node* rt;
    struct Node* pt;
} Node;

typedef struct {
    Node* root;
    int size;
} Tree;

Tree* tree_init();
int tree_add(Tree* t, int key);
int tree_remove(Tree* t, int key);
int tree_get_size(Tree* t);
int tree_print(Tree* t);
int tree_destroy(Tree *t);

#endif