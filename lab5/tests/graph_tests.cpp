#include <gtest/gtest.h>

extern "C" {
#include "../src/graph.h"
}

TEST(DijkstraTest, SimpleGraph) {
    Graph* graph = graph_init(4, 4);

    graph->edges[0] = {0, 1, 5};
    graph->edges[1] = {0, 2, 2};
    graph->edges[2] = {2, 1, 1};
    graph->edges[3] = {1, 3, 3};

    int dist[4];

    int result = graph_dijkstra(graph, 0, dist);

    EXPECT_EQ(result, 0);
    EXPECT_EQ(dist[0], 0);
    EXPECT_EQ(dist[1], 3);
    EXPECT_EQ(dist[2], 2);
    EXPECT_EQ(dist[3], 6);

    graph_destroy(graph);
}

TEST(DijkstraTest, OneVertexGraph) {
    Graph* graph = graph_init(1, 0);

    int dist[1];

    int result = graph_dijkstra(graph, 0, dist);

    EXPECT_EQ(result, 0);
    EXPECT_EQ(dist[0], 0);

    graph_destroy(graph);
}

TEST(DijkstraTest, UnreachableVertex) {
    Graph* graph = graph_init(3, 1);

    graph->edges[0] = {0, 1, 4};

    int dist[3];

    int result = graph_dijkstra(graph, 0, dist);

    EXPECT_EQ(result, 0);
    EXPECT_EQ(dist[0], 0);
    EXPECT_EQ(dist[1], 4);
    EXPECT_EQ(dist[2], INF);

    graph_destroy(graph);
}

TEST(DijkstraTest, InvalidStartVertex) {
    Graph* graph = graph_init(3, 1);

    graph->edges[0] = {0, 1, 4};

    int dist[3];

    int result = graph_dijkstra(graph, 10, dist);

    EXPECT_EQ(result, 1);

    graph_destroy(graph);
}

TEST(DijkstraTest, NegativeWeight) {
    Graph* graph = graph_init(3, 1);

    graph->edges[0] = {0, 1, -5};

    int dist[3];

    int result = graph_dijkstra(graph, 0, dist);

    EXPECT_EQ(result, 1);

    graph_destroy(graph);
}