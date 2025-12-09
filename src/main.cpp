#include "graph.hpp"
#include "partition.hpp"
#include <iostream>

void printAdjList(const Graph &g);
void printAdjMatrix(const Graph &g);

int main() {
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(3, 4);
    g.addEdge(4, 5);
    g.addEdge(2, 3); // ponte

    auto result = spectralBisect(g);

    std::cout << "Conductance: " << result.contundance << "\n";

    std::cout << "A: ";
    for (int v : result.groupA)
        std::cout << v << " ";
    std::cout << "\nB: ";
    for (int v : result.groupB)
        std::cout << v << " ";
}

void printAdjList(const Graph &g) {
    std::cout << "Adjacency List:\n";
    for (int i = 0; i < g.nV; i++) {
        std::cout << i << ": ";
        for (int j = 0; j < g.nV; j++) {
            if (g.adj[i][j] != 0)
                std::cout << j << " ";
        }
        std::cout << "\n";
    }
}

void printAdjMatrix(const Graph &g) {
	std::cout << "Adjacency Matrix:\n";
	for (int i = 0; i < g.nV; i++) {
		for (int j = 0; j < g.nV; j++) {
			std::cout << g.adj[i][j] << " ";
		}
		std::cout << "\n";
	}
}