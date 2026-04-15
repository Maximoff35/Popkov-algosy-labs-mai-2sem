#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "tree.h"

#define EPS 1e-6

void test_tree_init() {
    Tree* t = tree_init();
    assert(t != NULL);
    assert(t->root == NULL);
    tree_destroy(t);
}

void test_add_and_find() {
    Tree* t = tree_init();
    assert(t != NULL);
    int res = tree_add(t, "abc", 3.14f);
    assert(res == 1);

    float value = 0.0f;
    res = tree_find(t, "abc", &value);
    assert(res == 1);
    assert(fabs(value - 3.14f) < EPS);

    tree_destroy(t);
}

void test_duplicate_add() {
    Tree *t = tree_init();
    assert(t != NULL);
    int res1 = tree_add(t, "abc", 1.0f);
    int res2 = tree_add(t, "abc", 2.0f);

    assert(res1 == 1);
    assert(res2 == 0);

    float value = 0.0f;
    int res3 = tree_find(t, "abc", &value);
    assert(res3 == 1);
    assert(fabs(value - 1.0f) < EPS);

    tree_destroy(t);
}

void test_find_missing() {
    Tree* t = tree_init();
    assert(t != NULL);

    tree_add(t, "abc", 1.0f);

    float value = 0.0f;
    int res = tree_find(t, "zzz", &value);
    assert(res == 0);

    tree_destroy(t);
}

void test_delete_leaf() {
    Tree* t = tree_init();
    assert(t != NULL);

    tree_add(t, "b", 2.0f);
    tree_add(t, "a", 1.0f);
    tree_add(t, "c", 3.0f);

    int res = tree_delete(t, "a");
    assert(res == 1);

    float value = 0.0f;
    res = tree_find(t, "a", &value);
    assert(res == 0);

    res = tree_find(t, "b", &value);
    assert(res == 1);
    assert(fabs(value - 2.0f) < EPS);

    res = tree_find(t, "c", &value);
    assert(res == 1);
    assert(fabs(value - 3.0f) < EPS);

    tree_destroy(t);
}

void test_delete_node_with_two_children() {
    Tree* t = tree_init();
    assert(t != NULL);

    tree_add(t, "d", 4.0f);
    tree_add(t, "b", 2.0f);
    tree_add(t, "f", 6.0f);
    tree_add(t, "a", 1.0f);
    tree_add(t, "c", 3.0f);
    tree_add(t, "e", 5.0f);
    tree_add(t, "g", 7.0f);

    int res = tree_delete(t, "d");
    assert(res == 1);

    float value = 0.0f;

    res = tree_find(t, "d", &value);
    assert(res == 0);

    res = tree_find(t, "a", &value);
    assert(res == 1);
    assert(fabs(value - 1.0f) < EPS);

    res = tree_find(t, "c", &value);
    assert(res == 1);
    assert(fabs(value - 3.0f) < EPS);

    res = tree_find(t, "e", &value);
    assert(res == 1);
    assert(fabs(value - 5.0f) < EPS);

    res = tree_find(t, "g", &value);
    assert(res == 1);
    assert(fabs(value - 7.0f) < EPS);

    tree_destroy(t);
}

void main() {
    test_tree_init();
    test_add_and_find();
    test_duplicate_add();
    test_find_missing();
    test_delete_leaf();
    test_delete_node_with_two_children();
    printf("All tests passed.\n");
}