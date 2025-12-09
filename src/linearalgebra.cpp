#include "linearalgebra.hpp"
#include <Eigen/Dense>

/**
 * Converte uma matriz do tipo Matrix (std::vector<std::vector<double>>)
 * para Eigen::MatrixXd.
 */
static Eigen::MatrixXd toEigen(const Matrix &A) {
    int n = A.size();
    Eigen::MatrixXd mat(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            mat(i, j) = A[i][j];
    return mat;
}

/**
 * Converte uma matriz do tipo Eigen::MatrixXd
 */
static Matrix fromEigen(const Eigen::MatrixXd &mat) {
    int n = mat.rows();
    Matrix A(n, Vector(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            A[i][j] = mat(i, j);
    return A;
}

/**
 * Função para decomposição espectral de uma matriz simétrica.
 * 
 * @return Par contendo o vetor de autovalores e a matriz de autovetores.
 */
std::pair<Vector, Matrix> eigenDecomposition(const Matrix &A) {
    Eigen::MatrixXd M = toEigen(A);

    // Supondo matriz simétrica (laplaciana)
    Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> solver(M);

    // Verifica se a decomposição foi bem-sucedida
    if (solver.info() != Eigen::Success) {
        throw std::runtime_error("Eigen decomposition failed");
    }

    // Autovalores
    Eigen::VectorXd eigenValues = solver.eigenvalues();
    // Autovetores
    Eigen::MatrixXd eigenVectors = solver.eigenvectors();

    Vector eigenValuesVector(eigenValues.size());
    for (int i = 0; i < eigenValues.size(); i++)
        eigenValuesVector[i] = eigenValues(i);

    Matrix eigenVectorsMatrix = fromEigen(eigenVectors);

    return {eigenValuesVector, eigenVectorsMatrix};
}