#include <stdio.h>
#include "tree.h"
#include <stdlib.h>

int main() {
    if (!freopen("input.txt", "r", stdin)) {
        printf("Cannot open input.txt\n");
        return 1;
    }
    if (!freopen("output.txt", "w", stdout)) {
        return 1;
    }
    Tree* t = tree_init();
    if (!t) {
        printf("TreeInit error.\n");
        return 1;
    }

    int cmd;
    char key[7];
    float value;

    while (scanf("%d", &cmd) == 1) {
        switch (cmd) {
            case 1: {
                if (scanf("%6s %f", key, &value) != 2) {
                    printf("1 invalid command\n\n");
                    break;
                }
                printf("1 %s %f\n", key, value);
                tree_add(t, key, value);
                printf("\n");
                break;
            }

            case 2: {
                if (scanf("%6s", key) != 1) {
                    printf("2 invalid command\n\n");
                    break;
                }
                printf("2 %s\n", key);
                tree_delete(t, key);
                printf("\n");
                break;
            }
            
            case 3: {
                printf("3\n");
                tree_print(t);
                printf("\n");
                break;
            }
            
            case 4: {
                if (scanf("%6s", key) != 1) {
                    printf("4 invalid command\n\n");
                    break;
                }
                printf("4 %s\n", key);
                float found_value;
                int res = tree_find(t, key, &found_value);
                if (res == 1) printf("%f\n", found_value);
                printf("\n");
                break;
            }
            
            default:
                printf("%d unknown command\n\n", cmd);
                break;

        }
    }

    tree_destroy(t);
    return 0;
}
