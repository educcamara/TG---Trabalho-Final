#include<vector>

using namespace std;

using Matrix = vector<vector<double>>;
using Vector = vector<double>;

namespace LinearAlgebra {

	/// @brief Gera uma matriz identidade de ordem n
	static Matrix identity(int n) {
		Matrix I(n, Vector(n, 0.0));
		for (int i = 0; i < n; ++i) {
			I[i][i] = 1.0;
		}
		return I;
	}
}