cmake_minimum_required(VERSION 3.10)
project(PregelShortestPath)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(pregel_shortest_path
    main.cpp
    vertex.h
    shortest_path_vertex.h
    pregel_runner.h
)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Output directory
set_target_properties(pregel_shortest_path PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

