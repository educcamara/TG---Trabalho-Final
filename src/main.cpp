#include "graph.hpp"
#include "partition.hpp"
#include <iostream>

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