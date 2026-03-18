#include "route_model.h"
#include <iostream>

RouteModel::RouteModel(const std::vector<std::vector<int>> &node_map) : Model(node_map) {
    // Create RouteModel nodes.
    int counter = 0;
    for (const Model::Node &node : this->Model::Nodes()) {
        m_Nodes.emplace_back(Node(counter, this, node));
        counter++;
    }
    CreateNodeToWayHashmap();  // Changed to CreateNodeToWayHashmap
}

void RouteModel::CreateNodeToWayHashmap() {
    for (const Model::Way &way : Ways()) {
        for (int node_idx : way.nodes) {
            if (node_to_way.find(node_idx) == node_to_way.end()) {
                node_to_way[node_idx] = std::vector<const Model::Way *> ();
            }
            node_to_way[node_idx].push_back(&way);
        }
    }
}


RouteModel::Node *RouteModel::Node::FindNeighbor(std::vector<int> node_indices) {
    Node *closest_node = nullptr;

    for (int node_index : node_indices) {
        Node *candidate = &parent_model->SNodes()[node_index];
        if (this->distance(*candidate) != 0 && !candidate->visited) {
            if (closest_node == nullptr || this->distance(*candidate) < this->distance(*closest_node)) {
                closest_node = candidate;
            }
        }
    }
    return closest_node;
}

void RouteModel::Node::FindNeighbors() {
    for (auto &way : parent_model->node_to_way[this->index]) {
        RouteModel::Node *new_neighbor = this->FindNeighbor(way->nodes);
        if (new_neighbor) {
            this->neighbors.emplace_back(new_neighbor);
        }
    }
}

RouteModel::Node &RouteModel::FindClosestNode(int x, int y) {
    Node input;
    input.x = x;
    input.y = y;

    float min_dist = std::numeric_limits<float>::max();
    float dist;
    int closest_idx = -1;

    // Iterate over all ways and their nodes
    for (const Model::Way &way : Ways()) {
        for (int node_idx : way.nodes) {
            dist = input.distance(SNodes()[node_idx]);
            if (dist < min_dist) {
                closest_idx = node_idx;
                min_dist = dist;
            }
        }
    }

    // Ensure there's a valid closest node found
    assert(closest_idx >= 0 && "No closest node found!");
    return SNodes()[closest_idx];
}
