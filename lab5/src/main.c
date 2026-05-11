#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

int main() {
    int vertices_count;
    int edges_count;
    int start;

    printf("Enter the number of vertices: ");
    if (scanf("%d", &vertices_count) != 1) {
        printf("Input error.\n");
        return 1;
    }
    printf("Enter the number of edges: ");
    if (scanf("%d", &edges_count) != 1) {
        printf("Input error.\n");
        return 1;
    }

    Graph* graph = graph_init(vertices_count, edges_count);
    if (graph == NULL) {
        printf("Malloc error.\n");
        graph_destroy(graph);
        return 1;
    }
    if (graph_input_edges(graph) != 0) {
        graph_destroy(graph);
        return 1;
    }
    printf("Enter the starting vertex: ");
    if (scanf("%d", &start) != 1) {
        printf("Input error.\n");
        return 1;
    }

    graph_print_edges(graph);

    int* dist = malloc(vertices_count * sizeof(int));
    if (dist == NULL) {
        printf("Malloc error.\n");
        graph_destroy(graph);
        return 1;
    }
    if (graph_dijkstra(graph, start, dist) != 0) {
        printf("Dijkstra error.\n");
        free(dist);
        graph_destroy(graph);
        return 1;
    }
    graph_print_distances(dist, vertices_count, start);

    graph_destroy(graph);
    free(dist);
    return 0;
}