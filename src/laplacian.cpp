#include "laplacian.hpp"

Matrix laplacian(const Graph& g) {
	Matrix L(g.nV, Vector(g.nV, 0.0));

	for (int i = 0; i < g.nV; i++) {
		double degree = 0;
		for (int j = 0; j < g.nV; j++) {
			if (g.adj[i][j] != 0) {
				degree += g.adj[i][j];
				L[i][j] = -g.adj[i][j];
			}
		}
		L[i][i] = degree;
	}
	return L;
}

Vector degrees(const Graph& g) {
	Vector degs(g.nV, 0.0);

	for (int i = 0; i < g.nV; i++) {
		for (int j = 0; j < g.nV; j++) {
			degs[i] += g.adj[i][j];
		}
	}
	return degs;
}