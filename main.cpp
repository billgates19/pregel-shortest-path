#include <iostream>
#include <vector>
#include <memory>
#include "pregel_runner.h"
#include "shortest_path_vertex.h"

/**
 * Example: Find shortest paths from vertex 0 to all other vertices
 * 
 * Graph structure (directed):
 *   0 -> 1 (weight: 4)
 *   0 -> 2 (weight: 2)
 *   1 -> 2 (weight: 1)
 *   1 -> 3 (weight: 5)
 *   2 -> 3 (weight: 8)
 *   2 -> 4 (weight: 10)
 *   3 -> 4 (weight: 2)
 */

void createExampleGraph(PregelRunner<ShortestPathVertex>& runner) {
    // Create vertices
    for (int i = 0; i <= 4; i++) {
        auto vertex = std::make_shared<ShortestPathVertex>(i);
        runner.addVertex(vertex);
    }
    
    // Add edges (directed graph)
    runner.getVertex(0)->addOutEdge(1, 4.0);  // 0 -> 1: weight 4
    runner.getVertex(0)->addOutEdge(2, 2.0);  // 0 -> 2: weight 2
    
    runner.getVertex(1)->addOutEdge(2, 1.0);  // 1 -> 2: weight 1
    runner.getVertex(1)->addOutEdge(3, 5.0);  // 1 -> 3: weight 5
    
    runner.getVertex(2)->addOutEdge(3, 8.0);  // 2 -> 3: weight 8
    runner.getVertex(2)->addOutEdge(4, 10.0); // 2 -> 4: weight 10
    
    runner.getVertex(3)->addOutEdge(4, 2.0);  // 3 -> 4: weight 2
    
    std::cout << "Graph created with 5 vertices (0-4)" << std::endl;
    std::cout << "Source vertex: 0" << std::endl;
    std::cout << "Edges:" << std::endl;
    std::cout << "  0 -> 1 (4), 0 -> 2 (2)" << std::endl;
    std::cout << "  1 -> 2 (1), 1 -> 3 (5)" << std::endl;
    std::cout << "  2 -> 3 (8), 2 -> 4 (10)" << std::endl;
    std::cout << "  3 -> 4 (2)" << std::endl;
}

void createCustomGraph(PregelRunner<ShortestPathVertex>& runner) {
    // Create a larger example graph
    for (int i = 0; i <= 6; i++) {
        auto vertex = std::make_shared<ShortestPathVertex>(i);
        runner.addVertex(vertex);
    }
    
    // Add edges
    runner.getVertex(0)->addOutEdge(1, 2.0);
    runner.getVertex(0)->addOutEdge(2, 6.0);
    runner.getVertex(1)->addOutEdge(2, 3.0);
    runner.getVertex(1)->addOutEdge(3, 1.0);
    runner.getVertex(2)->addOutEdge(3, 1.0);
    runner.getVertex(2)->addOutEdge(4, 4.0);
    runner.getVertex(3)->addOutEdge(5, 3.0);
    runner.getVertex(4)->addOutEdge(5, 2.0);
    runner.getVertex(5)->addOutEdge(6, 1.0);
    
    std::cout << "Custom graph created with 7 vertices (0-6)" << std::endl;
    std::cout << "Source vertex: 0" << std::endl;
}

int main() {
    std::cout << "=========================================" << std::endl;
    std::cout << "Pregel-based Shortest Path Computation" << std::endl;
    std::cout << "=========================================\n" << std::endl;
    
    // Create Pregel runner
    PregelRunner<ShortestPathVertex> runner;
    runner.setMaxSupersteps(50);
    
    // Create graph (choose one example)
    int choice = 2;  // Change to 2 for custom graph
    
    if (choice == 1) {
        createExampleGraph(runner);
    } else {
        createCustomGraph(runner);
    }
    
    std::cout << "\n";
    
    // Run Pregel computation
    runner.run();
    
    // Print results
    runner.printResults();
    
    std::cout << "\n=========================================" << std::endl;
    std::cout << "Expected shortest distances from vertex 0:" << std::endl;
    std::cout << "  Vertex 0: 0" << std::endl;
    std::cout << "  Vertex 1: 4" << std::endl;
    std::cout << "  Vertex 2: 2" << std::endl;
    std::cout << "  Vertex 3: 9 (via 0->1->3 or 0->2->...)" << std::endl;
    std::cout << "  Vertex 4: 11 (via 0->1->3->4)" << std::endl;
    std::cout << "=========================================" << std::endl;
    
    return 0;
}

