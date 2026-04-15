#include "tree.h"
#include <stdlib.h>
#include <stdio.h>

Tree* tree_init() {
    Tree* t = (Tree*)malloc(sizeof(Tree));
    if (!t) {
        printf("Malloc error.\n");
        return NULL;
    }
    t->root = NULL;
    t->size = 0;
    return t;
}

Node* node_create(int key, Node* parent) {
    Node* n = (Node*)malloc(sizeof(Node));
    if (!n) {
        printf("Malloc error.\n");
        return NULL;
    }
    n->value = key;
    n->lt = NULL;
    n->rt = NULL;
    n->pt = parent;
    return n;
}

int node_add(Node** n, int key, Node* parent) {
    if (*n == NULL) {
        Node* new = node_create(key, parent);
        if (new == NULL) return -1;
        *n = new;
        return 1;
    }

    if ((*n)->value == key) {
        return 0;
    } else if (key < (*n)->value) {
        return node_add(&((*n)->lt), key, *n);
    } else {
        return node_add(&((*n)->rt), key, *n);
    }
}

int tree_add(Tree* t, int key) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return -1;
    }
    int p = node_add(&(t->root), key, NULL);
    if (p == -1) return -1;
    else if (p == 0) return 0;
    else {
        t->size ++;
        return 1;
    }
}

Node* node_find(Node* n, int key) {
    if (n == NULL) return NULL;
    if (n->value == key) return n;
    if (key < n->value) return node_find(n->lt, key);
    return node_find(n->rt, key);
}

Node* get_min(Node* n) {
    if (n == NULL) return NULL;

    if (n->lt == NULL) return n;
    else return get_min(n->lt);
}

int tree_change_node(Tree* t, Node* n1, Node* n2) {
    if (n1->pt == NULL) {
        t->root = n2;
    } else if (n1->pt->lt == n1) {
        n1->pt->lt = n2;
    } else {
        n1->pt->rt = n2;
    }
    if (n2 != NULL) n2->pt = n1->pt;
    return 0;
}

int tree_remove(Tree* t, int key) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return -1;
    }
    Node* n = node_find(t->root, key);
    if (n == NULL) {
        printf("Error. The node does not exist.\n");
        return -1;
    }

    if ((n->lt == NULL) && (n->rt == NULL)) {
        tree_change_node(t, n, NULL);
        free(n);
    } else if ((n->lt == NULL) && (n->rt != NULL)) {
        tree_change_node(t, n, n->rt);
        free(n);
    } else if ((n->lt != NULL) && (n->rt == NULL)) {
        tree_change_node(t, n, n->lt);
        free(n);
    } else {
        Node* mn = get_min(n->rt);
        if (mn == NULL) {
            printf("Error when deleting.\n");
            return -1;
        }
        
        if (mn != n->rt) {
            tree_change_node(t, mn, mn->rt);
            tree_change_node(t, n, mn);
            mn->rt = n->rt;
            n->rt->pt = mn;
            mn->lt = n->lt;
            n->lt->pt = mn;
        } else {
            tree_change_node(t, n, mn);
            mn->lt = n->lt;
            n->lt->pt = mn;
        }
        free(n);
    }

    t->size -= 1;
    printf("The element has been deleted.\n");
    return 0;
}

int tree_get_size(Tree* t) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return -1;
    }
    return t->size;
}

int node_print(Node* n, int d) {
    if (n == NULL) return 0;
    node_print(n->rt, d + 1);
    for (int i=0; i<d; i++) printf("   ");
    printf("%d\n", n->value);
    node_print(n->lt, d + 1);
    return 0;
}

int tree_print(Tree* t) {
    if (!t) {
        printf("Error. The tree does not exist.\n");
        return -1;
    }
    if (t->root == NULL) {
        printf("The tree is empty.\n");
        return 0;
    }
    node_print(t->root, 0);
    return 0;
}

int node_free(Node* n) {
    if (n == NULL) return 0;
    node_free(n->lt);
    node_free(n->rt);
    free(n);
    return 0;
}

int tree_destroy(Tree *t) {
    if (t == NULL) return 0;
    node_free(t->root);
    free(t);
    return 0;
}