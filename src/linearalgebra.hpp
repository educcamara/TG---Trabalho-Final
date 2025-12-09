#pragma once
#include "graph.hpp"
#include <utility>

/** 
 * Função para decomposição espectral de uma matriz simétrica.
 * @return Par contendo o vetor de autovalores e a matriz de autovetores.
 */
std::pair<Vector, Matrix> eigenDecomposition(const Matrix &A);