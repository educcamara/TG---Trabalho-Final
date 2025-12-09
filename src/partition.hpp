#pragma once
#include "graph.hpp"

struct PartitionResult {
	std::vector<int> groupA;
	std::vector<int> groupB;

	double contundance = 0.0;
};

/**
 * Realiza a bissecção espectral do grafo g.
 * @return Estrutura contendo os dois grupos resultantes e a contundência da partição.
 */
PartitionResult spectralBisect(const Graph& g);