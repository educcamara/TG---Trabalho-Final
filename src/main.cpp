#include "graph.hpp"
#include "laplacian.hpp"
#include "linearalgebra.hpp"
#include "partition.hpp"
#include <iostream>

void printMatrix(const Matrix &M, const std::string &title);
Matrix extractSubgraphAdjacency(const Graph &g,
                                const std::vector<int> &vertices);
void printEigenData(const Vector &evals, const Matrix &evecs);

int main() {
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(4, 5);

    // matriz de adjacência
    printMatrix(g.adj, "Adjacency Matrix");

    // laplaciana
    Matrix L = laplacian(g);
    printMatrix(L, "Laplacian Matrix");

    // autovalores e autovetores
    auto [evals, evecs] = eigenDecomposition(L);
    printEigenData(evals, evecs);

    // bisseção espectral
    auto result = spectralBisect(g);

    std::cout << "\nConductance: " << result.contundance << "\n";

    std::cout << "\nGroup A: ";
    for (int v : result.groupA)
        std::cout << v << " ";
    std::cout << "\nGroup B: ";
    for (int v : result.groupB)
        std::cout << v << " ";

    // subgrafos
    Matrix subA = extractSubgraphAdjacency(g, result.groupA);
    Matrix subB = extractSubgraphAdjacency(g, result.groupB);

    printMatrix(subA, "Matriz de Adjacência — Subgrafo A");
    printMatrix(subB, "Matriz de Adjacência — Subgrafo B");

    return 0;
}

void printMatrix(const Matrix &M, const std::string &title) {
    std::cout << "\n" << title << ":\n";
    for (const auto &row : M) {
        for (double x : row)
            std::cout << x << " ";
        std::cout << "\n";
    }
}

Matrix extractSubgraphAdjacency(
	const Graph &g,
	const std::vector<int> &vertices
) {
    int k = vertices.size();
    Matrix sub(k, Vector(k, 0.0));

    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            sub[i][j] = g.adj[vertices[i]][vertices[j]];

    return sub;
}

void printEigenData(const Vector &evals, const Matrix &evecs) {
    std::cout << "\n=== Eigenvalues ===\n";
    for (double λ : evals)
        std::cout << λ << " ";
    std::cout << "\n";

    std::cout << "\n=== Eigenvectors (columns) ===\n";
    for (int i = 0; i < evecs.size(); i++) {
        for (int j = 0; j < evecs[i].size(); j++) {
            std::cout << evecs[i][j] << " ";
        }
        std::cout << "\n";
    }
}