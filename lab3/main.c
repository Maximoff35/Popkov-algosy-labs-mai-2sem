#include <stdio.h>
#include "parser.h"
#include "tree.h"
#include "transform.h"

int main() {
    char* input = "a*b*c-a*b*d";

    Node* root = parse(input);

    printf("Original expression:\n");
    print_expression(root);
    printf("\n\n");

    printf("Original tree:\n");
    print_tree(root, 0);

    Node* transformed = factor_difference(root);

    printf("\nTransformed expression:\n");
    print_expression(transformed);
    printf("\n\n");

    printf("Transformed tree:\n");
    print_tree(transformed, 0);

    free_tree(transformed);
    return 0;
}