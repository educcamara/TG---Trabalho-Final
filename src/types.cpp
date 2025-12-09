#include <vector>

using namespace std;

using Matrix = vector<vector<double>>;
using Vector = vector<double>;

struct Graph {
  int numVertices;
  Matrix adjacencyMatrix;

  Graph(int n) : numVertices(n), adjacencyMatrix(n, Vector(n, 0.0)) {}
};

struct PartitionResult {
  vector<int> groupA;
  vector<int> groupB;

  // Contundância (qualidade da partição)
  double contundance;
};

/** Gera uma matriz identidade de ordem n */
Matrix identity(int n) {
  Matrix I(n, Vector(n, 0.0));
  for (int i = 0; i < n; ++i) {
    I[i][i] = 1.0;
  }
  return I;
}