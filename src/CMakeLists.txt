cmake_minimum_required(VERSION 3.20)

project(libc_enhanced LANGUAGES C CXX CUDA)

set(CMAKE_CUDA_STANDARD 14)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CUDA_HOST_COMPILER gcc)
set(CMAKE_C_COMPILER gcc)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -march_native -O3 -Wall -Wextra")
set(CMAKE_CUDA_SEPARABLE_COMPILATION ON)

add_executable(main
    array.c
    computing.c
    data_structure.c
    num_computing.cu
    search.c
    sort.c
    string.c
    threading.c
    tester.c
    time.c
    vector_math.c
    os.c
)

find_package(CUDAToolkit REQUIRED)
target_link_libraries(main PRIVATE CUDA::cudart)