#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table.h"


void fill_sorted(Table* t) {
    for (int i=0; i < N; i++) {
        t->keys[i] = i + 1;
        sprintf(t->data[i], "elem_%d", i + 1);
    }
}

void fill_reverse(Table* t) {
    for (int i=0; i < N; i++) {
        t->keys[i] = N - i;
        sprintf(t->data[i], "elem_%d", N - i);
    }
}

void fill_random(Table* t) {
    for (int i=0; i < N; i++) {
        t->keys[i] = i + 1;
    }
    for (int i=N - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = t->keys[i];
        t->keys[i] = t->keys[j];
        t->keys[j] = tmp;
    }
    for (int i=0; i < N; i++) {
        sprintf(t->data[i], "elem_%d", t->keys[i]);
    }
}

void print_table(Table* t) {
    printf("Index\tKey\tData\n");
    for (int i=0; i<N; i++) {
        printf("%d\t%d\t%s\n", i, t->keys[i], t->data[i]);
    }
    printf("\n");
}

void swap_rows(Table* t, int i, int j) {
    int tmp_key = t->keys[i];
    t->keys[i] = t->keys[j];
    t->keys[j] = tmp_key;

    char tmp_data[STR_LEN];
    strcpy(tmp_data, t->data[i]);
    strcpy(t->data[i], t->data[j]);
    strcpy(t->data[j], tmp_data);
}

void shaker_sort(Table* t) {
    int lt = 0;
    int rt = N - 1;

    while (lt < rt) {
        for (int i=lt; i < rt; i++) {
            if (t->keys[i] > t->keys[i + 1]) {
                swap_rows(t, i, i + 1);
            }
        }
        rt--;

        for (int i=rt; i > lt; i--) {
            if (t->keys[i - 1] > t->keys[i]) {
                swap_rows(t, i - 1, i);
            }
        }
        lt++;
    }
}

int binary_search(Table* t, int key) {
    int lt = 0;
    int rt = N - 1;

    while (lt <= rt) {
        int m = (lt + rt) / 2;
        if (key == t->keys[m]) return m;
        else if (key < t->keys[m]) rt = m - 1;
        else lt = m + 1;
    }
    return -1;
}

