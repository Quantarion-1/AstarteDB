<<<<<<< HEAD
cmake_minimum_required(VERSION 3.16)
project(analytical_db C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_library(storage_lib src/storage/bitset.c)
target_include_directories(storage_lib PUBLIC include)

add_executable(analytical_db src/main.c)
=======
cmake_minimum_required(VERSION 3.16)
project(analytical_db C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_library(storage_lib src/storage/bitset.c)
target_include_directories(storage_lib PUBLIC include)

add_executable(analytical_db src/main.c)
>>>>>>> a33ae3c3d8c297818dc8689a5c635f50222edec1
target_link_libraries(analytical_db PRIVATE storage_lib)