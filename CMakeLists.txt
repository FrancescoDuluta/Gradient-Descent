cmake_minimum_required(VERSION 3.16)
project(gradient_descent LANGUAGES CXX)

# Standard C++11 puro (senza estensioni GNU)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Se non viene specificato un build type, compila in Release con -O2
# (sovrascrive il -O3 predefinito di CMake)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Tipo di build" FORCE)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

# Include del progetto ed ExprTk (SYSTEM sopprime i warning interni di exprtk.hpp)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/extern/include)

# Dipendenze grafiche
set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

# Sorgenti: sostituite i nomi con i vostri file .cpp effettivi
set(SOURCES
    src/main.cpp
    src/expr_function.cpp
    src/gradient_descent.cpp
    src/renderer.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

# Warning attivi solo sul vostro codice
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE glfw OpenGL::GL)