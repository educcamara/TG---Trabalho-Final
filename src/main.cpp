#include "graph.hpp"
#include "laplacian.hpp"
#include "linearalgebra.hpp"
#include "partition.hpp"
#include <iostream>

/** Imprime uma matriz */
void printMatrix(const Matrix &M, const std::string &title);
/** Extrai a matriz de adjacência de um subgrafo definido pelos vértices fornecidos */
Matrix extractSubgraphAdjacency(const Graph &g,
                                const std::vector<int> &vertices);
/** Imprime autovalores e autovetores */
void printEigenData(const Vector &evals, const Matrix &evecs);

int main() {
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(4, 5);

    // matriz de adjacência
    printMatrix(g.adj, "\033[36mMatriz de Adjacência\033[0m");

    // laplaciana
    Matrix L = laplacian(g);
    printMatrix(L, "\033[36mMatriz Laplaciana\033[0m");

    // autovalores e autovetores
    auto [evals, evecs] = eigenDecomposition(L);
    printEigenData(evals, evecs);

    // bisseção espectral
    auto result = spectralBisect(g);

    std::cout << "\n\033[35mCondutância:\033[0m "
              << "\033[32m" << result.contundance << "\033[0m\n";

    std::cout << "\n\033[33mGrupo A:\033[0m ";
    for (int v : result.groupA)
        std::cout << "\033[32m" << v << " \033[0m";

    std::cout << "\n\033[33mGrupo B:\033[0m ";
    for (int v : result.groupB)
        std::cout << "\033[32m" << v << " \033[0m";

    // subgrafos
    Matrix subA = extractSubgraphAdjacency(g, result.groupA);
    Matrix subB = extractSubgraphAdjacency(g, result.groupB);

    printMatrix(subA, "\033[36mMatriz de Adjacência — Subgrafo A\033[0m");
    printMatrix(subB, "\033[36mMatriz de Adjacência — Subgrafo B\033[0m");

    return 0;
}

void printMatrix(const Matrix &M, const std::string &title) {
    std::cout << "\n" << title << ":\n";
    for (const auto &row : M) {
        for (double x : row)
            std::cout << "\033[32m" << x << " \033[0m";
        std::cout << "\n";
    }
}

Matrix extractSubgraphAdjacency(const Graph &g,
                                const std::vector<int> &vertices) {
    int k = vertices.size();
    Matrix sub(k, Vector(k, 0.0));

    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++)
            sub[i][j] = g.adj[vertices[i]][vertices[j]];

    return sub;
}

void printEigenData(const Vector &evals, const Matrix &evecs) {
    std::cout << "\n\033[36mAutovalores:\033[0m\n";
    for (double lambda : evals)
        std::cout << "\033[32m" << lambda << " \033[0m";
    std::cout << "\n";

    std::cout << "\n\033[36mAutovetores (colunas):\033[0m\n";
    for (int i = 0; i < evecs.size(); i++) {
        for (int j = 0; j < evecs[i].size(); j++)
            std::cout << "\033[32m" << evecs[i][j] << " \033[0m";
        std::cout << "\n";
    }
}