# Versione minima di CMake richiesta.
cmake_minimum_required(VERSION 3.20)

# Nome del progetto e linguaggio.
project(Elaborato_AI LANGUAGES CXX)

# C++20 obbligatorio, senza estensioni del compilatore.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Libreria ed eseguibile.
add_subdirectory(src)

# Abilita i test.
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()