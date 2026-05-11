#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

Graph* graph_init(int vertices_count, int edges_count) {
    if (vertices_count <= 0 || edges_count < 0) {
        return NULL;
    }
    Graph* graph = malloc(sizeof(Graph));
    if (graph == NULL) return NULL;
    graph->vertices_count = vertices_count;
    graph->edges_count = edges_count;
    if (edges_count > 0) {
        graph->edges = malloc(edges_count * sizeof(Edge));
        if (graph->edges == NULL) {
            free(graph);
            return NULL;
        }
    } else {
        graph->edges = NULL;
    }
    return graph;
}

int graph_input_edges(Graph* graph) {
    if (graph == NULL) {
        return 1;
    }
    printf("Enter the edges in the format: from, to, weight.\n");
    for (int i=0; i<graph->edges_count; i++) {
        printf("Edge #%d: ", i + 1);
        if (scanf(
            "%d %d %d",
            &graph->edges[i].from,
            &graph->edges[i].to,
            &graph->edges[i].weight
        ) != 3) {
            printf("Input error.\n");
            return 1;
        }
    }
    return 0;
}

void graph_print_edges(const Graph* graph) {
    printf("\nThe list of edges:\n");
    for (int i=0; i<graph->edges_count; i++) {
        printf(
            "%d -> %d, weight = %d\n",
            graph->edges[i].from,
            graph->edges[i].to,
            graph->edges[i].weight
        );
    }
}

void graph_destroy(Graph* graph) {
    if (graph != NULL) {
        free(graph->edges);
        free(graph);
    }
}

int graph_dijkstra(const Graph* graph, int start, int* dist) {
    if (graph == NULL || dist == NULL) {
        return 1;
    }
    if (start < 0 || start >= graph->vertices_count) {
        return 1;
    }
    for (int i = 0; i < graph->edges_count; i++) {
        if (graph->edges[i].from < 0 || graph->edges[i].from >= graph->vertices_count ||
            graph->edges[i].to < 0 || graph->edges[i].to >= graph->vertices_count ||
            graph->edges[i].weight < 0) {
                return 1;
        }
    }
    int vertices_count = graph->vertices_count;
    int edges_count = graph->edges_count;
    int* visited = malloc(vertices_count * sizeof(int));
    if (visited == NULL) {
        printf("Malloc error.\n");
        return 1;
    }
    for (int i=0; i<vertices_count; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[start] = 0;
    for (int step=0; step < vertices_count; step++) {
        int current = -1;
        int min_dist = INF;
        for (int i=0; i<vertices_count; i++) {
            if (!visited[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                current = i;
            }
        }
        if (current == -1) {
            break;
        }
        visited[current] = 1;
        for (int i=0; i < edges_count; i++) {
            if (graph->edges[i].from == current) {
                int to = graph->edges[i].to;
                int weight = graph->edges[i].weight;
                if (!visited[to] && dist[current] != INF && dist[current] + weight < dist[to]) {
                    dist[to] = dist[current] + weight;
                }
            }
        }
    }
    free(visited);
    return 0;
}

void graph_print_distances(const int* dist, int vertices_count, int start) {
    printf("\nShortest distances from vertex %d:\n", start);
    for (int i=0; i<vertices_count; i++) {
        if (dist[i] == INF) {
            printf("No path to vertex %d\n", i);
        } else {
            printf("Distance to vertex %d: %d\n", i, dist[i]);
        }
    }
}