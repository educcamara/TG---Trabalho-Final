#pragma once
#include <vector>

using Matrix = std::vector<std::vector<double>>;
using Vector = std::vector<double>;

struct Graph {
	int nV;
	Matrix adj;

	explicit Graph( int n);
	void addEdge(int u, int v);
};