cmake_minimum_required(VERSION 3.20)

#command: cmake --build build

project(libc_enhanced LANGUAGES C CXX CUDA)

set(CMAKE_CUDA_STANDARD 14)
set(CMAKE_C_STANDARD 11)

# the 3 below commands are here for possible future use
# set(CMAKE_CUDA_HOST_COMPILER gcc)
# set(CMAKE_C_COMPILER gcc)
# set(CMAKE_CUDA_SEPARABLE_COMPILATION ON)

if(MSVC)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W4 /O2 /openmp:experimental")
else()
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fopenmp -march=native -O3 -Wall -Wextra")
endif()

find_package(CUDAToolkit REQUIRED)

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
    error.c
)

target_link_libraries(main PRIVATE CUDA::cudart)