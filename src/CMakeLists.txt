add_library(network_core
        graph/ListGraph.cpp
        graph/MatrixGraph.cpp
        generators/ERGenerator.cpp
        generators/WSGenerator.cpp
        generators/BAGenerator.cpp
        generators/SBMGenerator.cpp
        metrics/RA2Calculator.cpp
        metrics/NBCCalculator.cpp
        attacks/RandomAttack.cpp
        attacks/ScoreBasedAttack.cpp
        experiments/RobustnessExperiment.cpp
        experiments/BenchmarkExperiment.cpp
        experiments/RepresentationBenchmark.cpp
)

# Dove cercare gli header.
target_include_directories(network_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

# Programma principale.
add_executable(NetworkScience main.cpp)

# Collega il programma alla libreria.
target_link_libraries(NetworkScience PRIVATE network_core)