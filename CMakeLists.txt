cmake_minimum_required(VERSION 3.16)
project(BisectGraph CXX)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

#### Biblioteca Eigen
FetchContent_Declare(
    eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG 3.4.1
)
FetchContent_MakeAvailable(eigen)

### Biblioteca GraphViz
FetchContent_Declare(
	graphviz
	GIT_REPOSITORY https://gitlab.com/graphviz/graphviz.git
	GIT_TAG main
)
FetchContent_MakeAvailable(graphviz)

# Diretórios de Código fonte
file(GLOB SRC_FILES
	src/graph.cpp
	src/laplacian.cpp
	src/linearalgebra.cpp
	src/partition.cpp
)
add_library(core ${SRC_FILES})

target_include_directories(core PUBLIC
    ${eigen_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Linkar com GraphViz e pathplan
target_link_libraries(core
	PUBLIC
		gvc
		cgraph
		pathplan
)

### Executável
add_executable(bisect src/main.cpp)
target_link_libraries(bisect PRIVATE core)