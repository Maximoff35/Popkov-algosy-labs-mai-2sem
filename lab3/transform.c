#include "transform.h"
#include <stdlib.h>
#include <string.h>

#define MAX_FACTORS 128

void collect_factors(Node* root, Node** factors, int* count) {
    if (root == NULL) return;
    if ((root->type == NODE_OPERATOR) && (root->op == '*')) {
        collect_factors(root->left, factors, count);
        collect_factors(root->right, factors, count);
    } else {
        factors[*count] = root;
        (*count)++;
    }
}

Node* build_product(Node** factors, int count) {
    if (count == 0) {
        return create_number_node(1);
    }
    Node* result = clone_tree(factors[0]);
    for (int i=1; i<count; i++) {
        result = create_operator_node('*', result, clone_tree(factors[i]));
    }
    return result;
}

Node* factor_difference(Node* root) {
    if (root == NULL) return NULL;
    if (root->type == NODE_OPERATOR) {
        root->left = factor_difference(root->left);
        root->right = factor_difference(root->right);
    }
    if ((root->type != NODE_OPERATOR) || (root->op != '-')) {
        return root;
    }
    Node* left_factors[MAX_FACTORS];
    Node* right_factors[MAX_FACTORS];
    int left_count = 0;
    int right_count = 0;

    collect_factors(root->left, left_factors, &left_count);
    collect_factors(root->right, right_factors, &right_count);

    int used_right[MAX_FACTORS];
    for (int i=0; i < MAX_FACTORS; i++) {
        used_right[i] = 0;
    }
    
    Node* common[MAX_FACTORS];
    Node* left_rest[MAX_FACTORS];
    Node* right_rest[MAX_FACTORS];
    int common_count = 0;
    int left_rest_count = 0;
    int right_rest_count = 0;

    for (int i=0; i<left_count; i++) {
        int found = 0;
        for (int j=0; j<right_count; j++) {
            if ((!used_right[j]) && trees_equal(left_factors[i], right_factors[j])) {
                common[common_count++] = left_factors[i];
                used_right[j] = 1;
                found = 1;
                break;
            }
        }
        if (!found) {
            left_rest[left_rest_count++] = left_factors[i];
        }
    }

    for (int j=0; j<right_count; j++) {
        if (!used_right[j]) {
            right_rest[right_rest_count++] = right_factors[j];
        }
    }
    if (common_count == 0) {
        return root;
    }
    
    Node* common_product = build_product(common, common_count);
    Node* new_left = build_product(left_rest, left_rest_count);
    Node* new_right = build_product(right_rest, right_rest_count);
    Node* new_diff = create_operator_node('-', new_left, new_right);

    return create_operator_node('*', common_product, new_diff);
}

