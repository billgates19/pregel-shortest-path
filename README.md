# Pregel-based Shortest Path Computation

A C++ implementation of Google's Pregel graph processing framework, specifically designed to compute shortest paths in directed graphs.

## Overview

This project implements a vertex-centric programming model inspired by Google's Pregel framework. Each vertex:
- Maintains its state (distance from source)
- Receives messages from neighbors
- Sends messages to neighbors
- Votes to halt when no further updates are needed

The computation runs in **supersteps** (iterations) until all vertices vote to halt or a maximum number of supersteps is reached.

## Features

- **Vertex-centric computation model**: Each vertex independently processes messages and updates state
- **Message passing**: Vertices communicate by sending messages to neighbors
- **Vote to halt mechanism**: Vertices become inactive when no shorter path is found
- **Directed graph support**: Handles weighted directed graphs
- **Flexible framework**: Base classes allow easy extension for other graph algorithms

## Project Structure

```
pregel_shortest_path/
├── vertex.h                  # Base Vertex class
├── shortest_path_vertex.h    # Shortest path vertex implementation
├── pregel_runner.h           # Pregel computation framework
├── main.cpp                  # Example usage and graph creation
├── CMakeLists.txt           # CMake build configuration
├── Makefile                 # Makefile for building
└── README.md                # This file
```

## Building

### Using Makefile:
```bash
cd pregel_shortest_path
make
```

### Using CMake:
```bash
cd pregel_shortest_path
mkdir build
cd build
cmake ..
make
```

### Using g++ directly:
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o pregel_shortest_path main.cpp
```

## Running

```bash
./pregel_shortest_path
```

Or with Makefile:
```bash
make run
```

## Example Graph

The default example computes shortest paths from vertex 0:

```
Graph structure (directed):
   0 -> 1 (weight: 4)
   0 -> 2 (weight: 2)
   1 -> 2 (weight: 1)
   1 -> 3 (weight: 5)
   2 -> 3 (weight: 8)
   2 -> 4 (weight: 10)
   3 -> 4 (weight: 2)
```

**Expected Results:**
- Vertex 0: 0 (source)
- Vertex 1: 4
- Vertex 2: 2
- Vertex 3: 9
- Vertex 4: 11

## Algorithm Details

### Pregel Superstep Execution:

1. **Message Delivery Phase**: Messages sent in previous superstep are delivered to target vertices
2. **Compute Phase**: Each active vertex processes its messages:
   - Finds minimum distance from incoming messages
   - Updates its distance if shorter path found
   - Sends distance updates to all neighbors
   - Votes to halt if no improvement
3. **Halt Check**: If no vertices are active, computation terminates

### Shortest Path Implementation:

- Source vertex (ID 0) starts with distance 0
- All other vertices start with distance = infinity
- In each superstep, vertices propagate their distance + edge weight to neighbors
- Vertex updates its distance if it receives a smaller value
- Process continues until no vertex can find a shorter path (convergence)

## Extending the Framework

To implement other graph algorithms:

1. **Create a new Vertex subclass**: Inherit from `Vertex<ValueType, MessageType>`
2. **Implement compute()**: Define how your vertex processes messages
3. **Define message types**: Choose appropriate ValueType and MessageType
4. **Use PregelRunner**: The runner handles supersteps automatically

Example algorithms you could implement:
- PageRank
- Connected Components
- Minimum Spanning Tree
- Maximum Flow

## Requirements

- C++17 compatible compiler (g++, clang++, etc.)
- No external dependencies (uses only standard library)

## Notes

- This is a **single-machine implementation** for educational purposes
- Real Pregel runs on distributed clusters (like Apache Giraph)
- Maximum supersteps limit prevents infinite loops (default: 100)
- Unreachable vertices show distance = infinity

## References

- "Pregel: A System for Large-Scale Graph Processing" (Google, 2010)
- Apache Giraph: Distributed Pregel implementation
- GraphX (Apache Spark): Pregel-inspired graph processing

## License

Educational project - feel free to use and modify.

