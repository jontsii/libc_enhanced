cmake_minimum_required(VERSION 3.20)

project(libc_enhanced LANGUAGES C CXX CUDA)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CUDA_STANDARD 14)
set(CMAKE_CUDA_ARCHITECTURES 52)

find_package(CUDAToolkit REQUIRED)

set_source_files_properties(num_computing.cu PROPERTIES
    COMPILE_OPTIONS ""
)

add_library(libc_enhanced STATIC
    array.c
    computing.c
    data_structure.c
    num_computing.cu
    search.c
    sort.c
    string.c
    threading.c
    time.c
    vector_math.c
    os.c
    error.c
    networking.c
)

add_library(libc_enhanced SHARED
    array.c
    computing.c
    data_structure.c
    num_computing.cu
    search.c
    sort.c
    string.c
    threading.c
    time.c
    vector_math.c
    os.c
    error.c
    networking.c
)

if (MSVC)
target_link_libraries(main PRIVATE Synchronization.lib)
target_compile_options(main PRIVATE
    $<$<COMPILE_LANGUAGE:C>:/W4 /openmp:experimental /experimental:c11atomics>
)
elseif(CMAKE_C_COMPILER_ID "GNU")
target_compile_options(main PRIVATE 
    §<§<COMPILE_LANGUAGE:C>:-O3 -Wall -Wextra>
)
endif()

target_link_libraries(main PRIVATE CUDA::cudart)