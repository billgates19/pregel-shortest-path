#ifndef SHORTEST_PATH_VERTEX_H
#define SHORTEST_PATH_VERTEX_H

#include "vertex.h"
#include <limits>

/**
 * Vertex implementation for shortest path computation
 * ValueType: distance from source (double)
 * MessageType: distance update (double)
 */
class ShortestPathVertex : public Vertex<double, double> {
public:
    ShortestPathVertex(int id, double initial_distance = std::numeric_limits<double>::max())
        : Vertex(id), source_vertex(id == 0) {  // Vertex 0 is the source
        if (source_vertex) {
            value = 0.0;  // Source has distance 0
        } else {
            value = initial_distance;
        }
    }
    
    // Implement compute function following Pregel model
    void compute(MessageList& messages, int current_superstep) override {
        double min_distance = value;
        
        // Process incoming messages to find minimum distance
        for (const auto& msg : messages) {
            if (msg < min_distance) {
                min_distance = msg;
            }
        }
        
        bool updated = (min_distance < value);
        
        // Update vertex value if we found a shorter path
        if (updated) {
            value = min_distance;
        }
        
        // Send messages if:
        // 1. We're the source vertex in first superstep (value == 0 and no messages yet)
        // 2. Or we updated our distance (only send when we have new information)
        bool should_send = (source_vertex && value == 0.0 && messages.empty() && current_superstep == 0) || updated;
        
        if (should_send) {
            // Send distance updates to all neighbors
            for (const auto& edge : out_edges) {
                int neighbor_id = edge.first;
                double edge_weight = edge.second;
                double new_distance = value + edge_weight;
                sendMessageTo(neighbor_id, new_distance);
            }
        }
        
        // Vote to halt: vertex becomes inactive if:
        // - It didn't update its distance, AND
        // - It's not the source in initialization phase (superstep 0)
        // This means the vertex has converged to its optimal distance
        if (!updated && !(source_vertex && value == 0.0 && messages.empty() && current_superstep == 0)) {
            active = false;
        }
    }
    
    bool isSource() const { return source_vertex; }
    
private:
    bool source_vertex;
};

#endif // SHORTEST_PATH_VERTEX_H

