#include <stdio.h>
#include "tree.h"

int print_menu() {
    printf("\n==== Menu ====\n");
    printf("1) Add a node\n");
    printf("2) Visualize the tree\n");
    printf("3) Delete a node\n");
    printf("4) Number of vertices\n");
    printf("0) Exit\n");
    printf("Enter the value (int): ");
    return 0;
}

int main() {
    Tree* t = tree_init();
    if (t == NULL) {
        printf("Couldn't create a tree.\n");
        return 1;
    }
    int choice;
    while (1) {
        print_menu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                int key;
                printf("Enter the value (int): ");
                scanf("%d", &key);
                int res = tree_add(t, key);
                if (res == 1) printf("The node has been added.\n");
                else if (res == 0) printf("Such an element already exists.\n");
                else printf("Error when adding.\n");
                break;
            }
            case 2: {
                tree_print(t);
                break;
            }
            case 3: {
                int key;
                printf("Enter the value (int): ");
                scanf("%d", &key);
                tree_remove(t, key);
                break;
            }
            case 4: {
                printf("Number of vertices: %d\n", tree_get_size(t));
                break;
            }
            case 0: {
                tree_destroy(t);
                printf("Exit.\n");
                return 0;
            }
            default: {
                printf("Unknown menu item.\n");
                break;
            }
        }
    }
    return 0;
}