#pragma once

#include <vector>
#include <unordered_map>
#include <string>
#include <cstddef>

class Model
{
public:
    struct Node {
        int x = 0;
        int y = 0;
    };
    
    struct Way {
        std::vector<int> nodes;
    };
    
    Model( const std::vector<std::vector<int>> &node_map );
    
    std::vector<Way> &Ways() { return m_Ways; }
    std::vector<Node> &Nodes() { return m_Nodes; }
    const std::vector<Node> &Nodes() const { return m_Nodes; }

    auto MetricScale() const noexcept { return m_MetricScale; }   
    
private:
    void LoadData( const std::vector<std::vector<int>> &node_map );
    void CreateWay( int node1_idx, int node2_idx );
    
    std::vector<Node> m_Nodes;
    std::vector<Way> m_Ways;

    double m_MetricScale = 1.f;
};
