#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "table.h"

int main() {
    Table t;
    int key;
    int index;

    srand(time(NULL));

    printf("=== 1. Already sorted table ===\n");
    fill_sorted(&t);
    printf("Before sorting:\n");
    print_table(&t);
    shaker_sort(&t);
    printf("After sorting:\n");
    print_table(&t);

    printf("=== 2. Reverse order table ===\n");
    fill_reverse(&t);
    printf("Before sorting:\n");
    print_table(&t);
    shaker_sort(&t);
    printf("After sorting:\n");
    print_table(&t);

    printf("=== 3. Random table ===\n");
    fill_random(&t);
    printf("Before sorting:\n");
    print_table(&t);
    shaker_sort(&t);
    printf("After sorting:\n");
    print_table(&t);

    printf("Enter key for binary search: ");
    scanf("%d", &key);

    index = binary_search(&t, key);

    if (index != -1) {
        printf("Element found:\n");
        printf("Index: %d\n", index);
        printf("Key: %d\n", t.keys[index]);
        printf("Data: %s\n", t.data[index]);
    } else {
        printf("Element not found.\n");
    }

    return 0;
}