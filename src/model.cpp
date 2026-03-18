#include "model.h"
#include <iostream>
#include <string_view>
#include <cmath>
#include <algorithm>
#include <assert.h>

Model::Model( const std::vector<std::vector<int>> &node_map )
{
    LoadData(node_map);

}

void Model::LoadData( const std::vector<std::vector<int>> &node_map )
{
    int height = node_map.size();
    if (height == 0) return;
    int width = node_map[0].size();

    // Maps each traversable grid cell to its compact node index in m_Nodes.
    std::vector<int> grid_to_node(width * height, -1);
    
    // Create nodes based on the 1s in the node_map
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (node_map[y][x] == 0) {
                // Create a new node
                Node node;
                node.x = static_cast<int>(x);
                node.y = static_cast<int>(y);
                int node_index = static_cast<int>(m_Nodes.size());
                m_Nodes.emplace_back(node);
                grid_to_node[y * width + x] = node_index;
            }
        }
    }

    // Now, let's create some simple roads (ways) between adjacent nodes
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (node_map[y][x] == 0) {
                int current_node_idx = grid_to_node[y * width + x];

                // Check if the right neighbor is traversable
                if (x < width - 1 && node_map[y][x + 1] == 0) {
                    int right_node_idx = grid_to_node[y * width + (x + 1)];
                    CreateWay(current_node_idx, right_node_idx);
                }
                // Check if the bottom neighbor is traversable
                if (y < height - 1 && node_map[y + 1][x] == 0) {
                    int down_node_idx = grid_to_node[(y + 1) * width + x];
                    CreateWay(current_node_idx, down_node_idx);
                }
            }
        }
    }
}

void Model::CreateWay(int node1_idx, int node2_idx) {
    // This function creates a "way" (path) between two nodes
    Way new_way;
    new_way.nodes.emplace_back(node1_idx);
    new_way.nodes.emplace_back(node2_idx);
    m_Ways.emplace_back(new_way);
}
