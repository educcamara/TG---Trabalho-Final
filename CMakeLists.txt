cmake_minimum_required(VERSION 3.16)
project(BisectGraph CXX)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

# Eigen
FetchContent_Declare(
    eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG 3.4.1
)
FetchContent_MakeAvailable(eigen)

add_library(core
    src/graph.cpp
    src/laplacian.cpp
    src/linearalgebra.cpp
    src/partition.cpp
)

target_include_directories(core PUBLIC
    ${eigen_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Executável
add_executable(bisect src/main.cpp)
target_link_libraries(bisect PRIVATE core)