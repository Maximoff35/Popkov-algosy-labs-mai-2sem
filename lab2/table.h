#ifndef TABLE_H
#define TABLE_H

#define N 12
#define STR_LEN 100

typedef struct {
    int keys[N];
    char data[N][STR_LEN];
} Table;

void fill_sorted(Table* t);
void fill_reverse(Table* t);
void fill_random(Table* t);
void print_table(Table* t);
void shaker_sort(Table* t);
void swap_rows(Table* t, int i, int j);
int binary_search(Table* t, int key);

#endif