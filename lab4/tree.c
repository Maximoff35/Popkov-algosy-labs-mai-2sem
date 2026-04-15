#include "tree.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Tree* tree_init() {
    Tree* t = (Tree*)malloc(sizeof(Tree));
    if (!t) {
        printf("Malloc error.\n");
        return NULL;
    }
    t->root = NULL;
    return t;
}

Node* node_create(const char* key, float value, Node* parent) {
    if (!key || strlen(key) == 0 || strlen(key) > 6) {
        printf("KeyType error.\n");
        return NULL;
    }
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) {
        printf("Malloc error.\n");
        return NULL;
    }
    n->color = RED;
    strncpy(n->key, key, 6);
    n->key[6] = '\0';
    n->value = value;
    n->parent = parent;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* node_add(Node** node, const char* key, float value, Node* parent, int* status) {
    if (*node == NULL) {
        Node* new = node_create(key, value, parent);
        if (new == NULL) {
            *status = -1;
            return NULL;
        }
        *node = new;
        *status = 1;
        return new;
    }

    int cmp = strcmp(key, (*node)->key);
    if (cmp < 0) {
        return node_add(&((*node)->left), key, value, *node, status);
    } else if (cmp > 0) {
        return node_add(&((*node)->right), key, value, *node, status);
    } else {
        *status = 0;
        return NULL;
    }
}

Node* grandparent(Node* n) {
    if (n && n->parent) return n->parent->parent;
    return NULL;
}

Node* uncle(Node* n) {
    Node* g = grandparent(n);
    if (!g) return NULL;
    if (n->parent == g->left) return g->right;
    return g->left;
}

Node* sibling(Node* n) {
    if (!n || !n->parent) return NULL;

    if (n == n->parent->left)
        return n->parent->right;
    else
        return n->parent->left;
}

int node_color(Node* n) {
    return n ? n->color : BLACK;
}

void left_rotate(Tree* t, Node* x) {
    if (!t || !x || !x->right) return;
    Node* y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent) {
        t->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}

void right_rotate(Tree* t, Node* x) {
    if (!t || !x || !x->left) return;
    Node* y = x->left;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    y->parent = x->parent;
    if (!x->parent) {
        t->root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    y->right = x;
    x->parent = y;
}

void fix_add(Tree* t, Node* node) {
    while (node != t->root && node_color(node->parent) == RED) {
        Node* p = node->parent;
        Node* g = grandparent(node);
        Node* u = uncle(node);
        if (!g) break;
        if (node_color(u) == RED) {
            p->color = BLACK;
            u->color = BLACK;
            g->color = RED;
            node = g;
            continue;
        }
        if (p == g->left) {
            if (node == p->right) {
                node = p;
                left_rotate(t, node);
                p = node->parent;
                g = grandparent(node);
            }
            p->color = BLACK;
            g->color = RED;
            right_rotate(t, g);
        } else {
            if (node == p->left) {
                node = p;
                right_rotate(t, node);
                p = node->parent;
                g = grandparent(node);
            }
            p->color = BLACK;
            g->color = RED;
            left_rotate(t, g);
        }
    }
    if (t->root) t->root->color = BLACK;
}

int tree_add(Tree* t, const char* key, float value) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return -1;
    }
    int status;

    Node* node = node_add(&(t->root), key, value, NULL, &status);
    if (status == 0) {
        printf("Such an element already exists.\n");
        return 0;
    }
    if (status == -1) return -1;

    fix_add(t, node);
    printf("OK\n");
    return 1;
}

Node* node_find(Node* node, const char* key) {
    if (!node || !key) return NULL;
    int cmp = strcmp(key, node->key);
    if (cmp == 0) {
        return node;
    } else if (cmp < 0) {
        return node_find(node->left, key);
    } else {
        return node_find(node->right, key);
    }
}

int tree_find(Tree* t, const char* key, float* value) {
    if (!t || !key || !value) {
        printf("Tree, key or value pointer does not exist.\n");
        return -1;
    }
    Node* node = node_find(t->root, key);
    if (!node) {
        printf("Element not found.\n");
        return 0;
    }
    *value = node->value;
    return 1;
}

void node_print(Node* n, int d) {
    if (n == NULL) return;
    node_print(n->right, d + 1);
    for (int i=0; i<d; i++) printf("        ");
    printf("(%c) %s->%.2f\n", n->color ? 'R' : 'B', n->key, n->value);
    node_print(n->left, d + 1);
}

void tree_print(Tree* t) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return;
    }
    if (t->root == NULL) {
        printf("The tree is empty.\n");
        return;
    }
    node_print(t->root, 0);
}

void node_free(Node* n) {
    if (n == NULL) return;
    node_free(n->left);
    node_free(n->right);
    free(n);
}

void tree_destroy(Tree* t) {
    if (t == NULL) return;
    node_free(t->root);
    free(t);
}

Node* node_min(Node* node) {
    if (!node) return NULL;
    while (node->left) node = node->left;
    return node;
}

void transplant(Tree* t, Node* u, Node* v) {
    if (!t || !u) return;
    if (!u->parent) {
        t->root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v) {
        v->parent = u->parent;
    }
}

void fix_delete(Tree* t, Node* x, Node* x_parent) {
    while (x != t->root && node_color(x) == BLACK) {
        if (x == (x_parent ? x_parent->left : NULL)) {
            Node* w = x_parent ? x_parent->right : NULL;
            if (node_color(w) == RED) {
                w->color = BLACK;
                x_parent->color = RED;
                left_rotate(t, x_parent);
                w = x_parent->right;
            }

            if (node_color(w ? w->left : NULL) == BLACK && node_color(w ? w->right : NULL) == BLACK) {
                if (w) w->color = RED;
                x = x_parent;
                x_parent = x ? x->parent : NULL;
            }

            else {

                if (node_color(w ? w->right : NULL) == BLACK) {
                    if (w && w->left) w->left->color = BLACK;
                    if (w) {
                        w->color = RED;
                        right_rotate(t, w);
                    }
                    w = x_parent ? x_parent->right : NULL;
                }

                if (w) w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w && w->right) w->right->color = BLACK;
                left_rotate(t, x_parent);

                x = t->root;
                break;
            }
        } else {
            Node* w = x_parent ? x_parent->left : NULL;
            if (node_color(w) == RED) {
                w->color = BLACK;
                x_parent->color = RED;
                right_rotate(t, x_parent);
                w = x_parent->left;
            }

            if (node_color(w ? w->right : NULL) == BLACK && node_color(w ? w->left : NULL) == BLACK) {
                if (w) w->color = RED;
                x = x_parent;
                x_parent = x ? x->parent : NULL;
            }

            else {
                
                if (node_color(w ? w->left : NULL) == BLACK) {
                    if (w && w->right) w->right->color = BLACK;
                    if (w) {
                        w->color = RED;
                        left_rotate(t, w);
                    }
                    w = x_parent ? x_parent->left : NULL;
                }

                if (w) w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w && w->left) w->left->color = BLACK;
                right_rotate(t, x_parent);
                
                x = t->root;
                break;
            }
        }
    }
    if (x) x->color = BLACK;
}

int tree_delete(Tree* t, const char* key) {
    if (!t || !key) {
        printf("Tree or key does not exist.\n");
        return -1;
    }
    Node* z = node_find(t->root, key);
    if (!z) {
        printf("Element not found.\n");
        return 0;
    }

    Node* y = z;
    int y_original_color = y->color;

    Node* x = NULL;
    Node* x_parent = NULL;

    if (!z->left) {
        x = z->right;
        x_parent = z->parent;
        transplant(t, z, z->right);
    }
    else if (!z->right) {
        x = z->left;
        x_parent = z->parent;
        transplant(t, z, z->left);
    }
    else {
        y = node_min(z->right);
        y_original_color = y->color;
        x = y->right;

        if (y->parent == z) {
            x_parent = y;
            if (x) x->parent = y;
        } else {
            x_parent = y->parent;
            transplant(t, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(t, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (y_original_color == BLACK) {
        fix_delete(t, x, x_parent);
    }

    printf("OK.\n");
    return 1;
}