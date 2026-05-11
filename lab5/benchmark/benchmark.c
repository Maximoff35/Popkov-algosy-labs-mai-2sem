#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../src/graph.h"

void fill_random_graph(Graph* graph) {
    for (int i = 0; i < graph->edges_count; i++) {
        graph->edges[i].from = rand() % graph->vertices_count;
        graph->edges[i].to = rand() % graph->vertices_count;
        graph->edges[i].weight = 1 + rand() % 100;
    }
}

void run_benchmark(int vertices_count, int edges_count) {
    Graph* graph = graph_init(vertices_count, edges_count);

    if (graph == NULL) {
        printf("Graph creation error.\n");
        return;
    }

    fill_random_graph(graph);

    int* dist = malloc(vertices_count * sizeof(int));

    if (dist == NULL) {
        printf("Malloc error.\n");
        graph_destroy(graph);
        return;
    }

    clock_t start_time = clock();

    graph_dijkstra(graph, 0, dist);

    clock_t end_time = clock();

    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf(
        "Vertices: %d, Edges: %d, Time: %.6f seconds\n",
        vertices_count,
        edges_count,
        elapsed_time
    );

    free(dist);
    graph_destroy(graph);
}

int main() {
    srand(1);

    run_benchmark(100, 500);
    run_benchmark(500, 2500);
    run_benchmark(1000, 5000);
    run_benchmark(5000, 25000);
    run_benchmark(10000, 50000);

    return 0;
}