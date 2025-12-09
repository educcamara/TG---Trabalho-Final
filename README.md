# Trabalho Final de Teoria dos Grafos

Eduardo Cordeiro da Camara – 22352924

## Sobre

Este repositório implementa a **bissecção espectral de grafos**, que se trata de uma técnica que extrai os autovalores e autovetores de uma matriz que representa algumas propriedades de um grafo (chama de **matriz Laplaciana**) para particionar o grafo em dois subconjuntos de vértices, minimizando o número de arestas entre os subconjuntos.

Esse algoritmo identifica cortes com baixa contundância usando o **vetor de Fiedler**, separando o grafo em dois subgrafos.

## Como Usar

Requisitos:
- CMake >= 3.16
- Compilador C++17

Para configurar o projeto:

```shell
mkdir build
cd build
cmake ..
cmake --build .
```

Para rodar o exemplo (dentro do diretório `build`):

```shell
./bisect
```

## Estrutura Geral

```txt
src/
  graph.*          // estrutura do grafo
  laplacian.*      // cálculo da matriz Laplaciana
  linearalgebra.*  // autovalores/autovetores (Eigen)
  partition.*      // algoritmo de bisseção espectral
  main.cpp         // executável com exemplo simples
```