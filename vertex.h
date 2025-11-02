#ifndef VERTEX_H
#define VERTEX_H

#include <vector>
#include <map>
#include <limits>
#include <iostream>

/**
 * Base Vertex class following Pregel's vertex-centric programming model
 * Each vertex can send messages to neighbors and update its state
 */
template<typename ValueType, typename MessageType>
class Vertex {
public:
    using MessageList = std::vector<MessageType>;
    
    Vertex(int id) : vertex_id(id), active(true) {}
    virtual ~Vertex() = default;
    
    int getId() const { return vertex_id; }
    bool isActive() const { return active; }
    void setActive(bool a) { active = a; }
    
    // Add outgoing edge to neighbor
    void addOutEdge(int neighbor_id, ValueType weight) {
        out_edges[neighbor_id] = weight;
    }
    
    // Get outgoing edges
    const std::map<int, ValueType>& getOutEdges() const {
        return out_edges;
    }
    
    // Process incoming messages - to be implemented by subclasses
    virtual void compute(MessageList& messages, int current_superstep) = 0;
    
    // Send message to a specific vertex (called during compute)
    void sendMessageTo(int target_id, const MessageType& message) {
        pending_messages[target_id].push_back(message);
    }
    
    // Get pending messages (used by framework to deliver them)
    const std::map<int, MessageList>& getPendingMessages() const {
        return pending_messages;
    }
    
    // Clear pending messages after they are delivered
    void clearPendingMessages() {
        pending_messages.clear();
    }
    
    // Get current value/state of the vertex
    ValueType getValue() const { return value; }
    void setValue(ValueType v) { value = v; }
    
protected:
    int vertex_id;
    ValueType value;
    bool active;
    std::map<int, ValueType> out_edges;  // neighbor_id -> edge_weight
    std::map<int, MessageList> pending_messages;  // target_id -> messages
};

#endif // VERTEX_H

