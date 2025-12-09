#include "graph.hpp"

Graph::Graph(int n) : nV(n), adj(n, Vector(n, 0.0)) {}

void Graph::addEdge(int u, int v) {
  adj[u][v] = 1.0;
  adj[v][u] = 1.0;
}