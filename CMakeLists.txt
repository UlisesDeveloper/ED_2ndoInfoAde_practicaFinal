cmake_minimum_required(VERSION 3.16)

project(SistemaMatriculas LANGUAGES CXX)

add_executable(sistema_matriculas
    src/main.cpp
    src/estudiante.cpp
    src/sistemaMatriculas.cpp
    src/asignatura.cpp
)

target_include_directories(sistema_matriculas PRIVATE include)
target_compile_features(sistema_matriculas PRIVATE cxx_std_17)
