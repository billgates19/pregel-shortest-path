#ifndef PREGEL_RUNNER_H
#define PREGEL_RUNNER_H

#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <limits>
#include <iostream>
#include "vertex.h"
#include "shortest_path_vertex.h"

/**
 * PregelRunner: Executes the Pregel computation framework
 * Manages supersteps, message passing, and vertex state
 */
template<typename VertexType>
class PregelRunner {
public:
    PregelRunner() : current_superstep(0), max_supersteps(100) {}
    
    // Set maximum number of supersteps (prevent infinite loops)
    void setMaxSupersteps(int max) { max_supersteps = max; }
    
    // Add a vertex to the graph
    void addVertex(std::shared_ptr<VertexType> vertex) {
        vertices[vertex->getId()] = vertex;
    }
    
    // Get vertex by ID
    std::shared_ptr<VertexType> getVertex(int id) {
        return vertices[id];
    }
    
    // Execute Pregel computation
    void run() {
        std::cout << "Starting Pregel computation for shortest path..." << std::endl;
        
        current_superstep = 0;
        
        // Superstep 0: Initialize - source vertex sends initial messages
        std::cout << "\n--- Superstep 0 (Initialization) ---" << std::endl;
        initialize();
        
        while (current_superstep < max_supersteps) {
            current_superstep++;
            std::cout << "\n--- Superstep " << current_superstep << " ---" << std::endl;
            
            // Phase 1: Deliver messages from previous superstep
            // Returns true if any new messages were sent during this superstep
            bool messages_sent = deliverMessages();
            
            // Phase 2: Check if any vertex is still active
            bool any_active = checkActive();
            
            // Phase 3: Check if we should halt
            // Halt if no vertices are active OR no messages were sent (no progress possible)
            if (!any_active || !messages_sent) {
                if (!any_active) {
                    std::cout << "All vertices voted to halt. Computation complete." << std::endl;
                } else {
                    std::cout << "No messages sent - computation converged. Halting." << std::endl;
                }
                break;
            }
        }
        
        if (current_superstep >= max_supersteps) {
            std::cout << "Reached maximum supersteps limit." << std::endl;
        }
        
        std::cout << "\nComputation finished after " << current_superstep << " superstep(s)." << std::endl;
    }
    
    // Print results
    void printResults() {
        std::cout << "\n=== Shortest Path Results ===" << std::endl;
        for (const auto& pair : vertices) {
            auto vertex = pair.second;
            double distance = vertex->getValue();
            if (distance == std::numeric_limits<double>::max()) {
                std::cout << "Vertex " << vertex->getId() 
                         << ": UNREACHABLE" << std::endl;
            } else {
                std::cout << "Vertex " << vertex->getId() 
                         << ": " << distance << std::endl;
            }
        }
    }
    
private:
    std::map<int, std::shared_ptr<VertexType>> vertices;
    int current_superstep;
    int max_supersteps;
    
    // Deliver messages from previous superstep to current vertices
    // Returns true if any messages were sent during this superstep
    bool deliverMessages() {
        bool any_messages_sent = false;
        
        for (auto& pair : vertices) {
            auto vertex = pair.second;
            
            // Collect all messages destined for this vertex
            typename VertexType::MessageList incoming_messages;
            
            for (auto& sender_pair : vertices) {
                auto sender = sender_pair.second;
                auto pending = sender->getPendingMessages();
                
                if (pending.find(vertex->getId()) != pending.end()) {
                    const auto& msgs = pending.at(vertex->getId());
                    incoming_messages.insert(incoming_messages.end(), 
                                            msgs.begin(), msgs.end());
                }
            }
            
            // Process vertex if it has messages OR is already active (needs to vote to halt)
            if (!incoming_messages.empty() || vertex->isActive()) {
                if (!incoming_messages.empty()) {
                    vertex->setActive(true);
                }
                // Process messages (or empty if just checking for halt)
                vertex->compute(incoming_messages, current_superstep);
                
                // Check if this vertex sent any messages
                if (!vertex->getPendingMessages().empty()) {
                    any_messages_sent = true;
                }
            }
        }
        
        // Clear all pending messages after delivery
        for (auto& pair : vertices) {
            pair.second->clearPendingMessages();
        }
        
        return any_messages_sent;
    }
    
    // Initialize superstep 0 - source vertex sends messages
    void initialize() {
        for (auto& pair : vertices) {
            auto vertex = pair.second;
            // Activate source vertex (ID 0) and let it send initial messages
            if (vertex->getId() == 0) {
                vertex->setActive(true);
                // Create empty message list for initialization
                typename VertexType::MessageList empty_messages;
                vertex->compute(empty_messages, 0 /* current superstep */);
            } else {
                vertex->setActive(false);
            }
        }
    }
    
    // Check if any vertex is active
    bool checkActive() {
        bool any_active = false;
        
        for (auto& pair : vertices) {
            if (pair.second->isActive()) {
                any_active = true;
                break;
            }
        }
        
        return any_active;
    }
    
};

#endif // PREGEL_RUNNER_H

