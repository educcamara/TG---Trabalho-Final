#include <algorithm>
#include <limits>

#include "partition.hpp"
#include "laplacian.hpp"
#include "linearalgebra.hpp"


/**
 * Realiza o corte por varredura (sweep cut) baseado na ordem dos vértices fornecida.
 */
static PartitionResult sweepCut(
	const Graph& g,
	const Vector& degrees,
	const std::vector<int>& order
) {
    int n = g.nV;
    double totalVol = 0;
    for (double d : degrees)
        totalVol += d;

    double best = std::numeric_limits<double>::infinity();
    int bestIdx = -1;

    for (int i = 0; i < n - 1; i++) {
        std::vector<bool> inS(n, false);
        for (int k = 0; k <= i; k++)
            inS[order[k]] = true;

        double volS = 0;
        for (int v = 0; v < n; v++)
            if (inS[v])
                volS += degrees[v];

        double volO = totalVol - volS;
        double minVol = std::min(volS, volO);

        double cut = 0;
        for (int u = 0; u < n; u++) {
            if (!inS[u])
                continue;
            for (int v = 0; v < n; v++) {
                if (inS[v])
                    continue;
                if (g.adj[u][v] != 0)
                    cut++;
            }
        }

        if (minVol > 0) {
            double phi = cut / minVol;
            if (phi < best) {
                best = phi;
                bestIdx = i;
            }
        }
    }

    PartitionResult r;
    r.contundance = best;

    for (int i = 0; i < n; i++) {
        if (i <= bestIdx)
            r.groupA.push_back(order[i]);
        else
            r.groupB.push_back(order[i]);
    }
    return r;
}

PartitionResult spectralBisect(const Graph& g) {
	Matrix L = laplacian(g);
	Vector degs = degrees(g);

	// Extrair autovalores e autovetores
	auto [eValues, eVectors] = eigenDecomposition(L);

	std::vector<std::pair<double, int>> indices(g.nV);
	for (int i = 0; i < g.nV; i++) {
		indices[i] = {eValues[i], i};
	}

	// Ordenar índices pelos autovalores
	std::sort(indices.begin(), indices.end());

	int fiedler = indices[1].second;

	// Criar vetor de pares (valor do autovetor de Fiedler, índice do nó)
	std::vector<std::pair<double, int>> nodes(g.nV);
	for (int i = 0; i<g.nV; i++) {
		nodes[i] = {eVectors[i][fiedler], i};
	}
	
	// Ordenar pelos valores do autovetor de Fiedler
	sort(nodes.begin(), nodes.end());

	std::vector<int> order;
	order.reserve(g.nV); // Reservar espaço para evitar realocações
	// Para cada nó ordenado, adicionar o índice do nó à ordem final
	for (auto& p : nodes) {
		order.push_back(p.second);
	}

	// Realizar o sweep cut para obter a partição final
	return sweepCut(g, degs, order);
}