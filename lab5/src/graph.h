#ifndef GRAPH_H
#define GRAPH_H

#define INF 1000000000

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

typedef struct {
    int vertices_count;
    int edges_count;
    Edge* edges;
} Graph;

Graph* graph_init(int vertices_count, int edges_count);
int graph_input_edges(Graph* graph);
void graph_print_edges(const Graph* graph);
void graph_destroy(Graph* graph);
int graph_dijkstra(const Graph* graph, int start, int* dist);
void graph_print_distances(const int* dist, int vertices_count, int start);

#endif