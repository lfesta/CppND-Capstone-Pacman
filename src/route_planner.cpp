#include "route_planner.h"
#include <algorithm>

RoutePlanner::RoutePlanner(RouteModel &model, int start_x, int start_y, int end_x, int end_y): m_Model(model) {

	start_node = &m_Model.FindClosestNode(start_x, start_y);

  	end_node = &m_Model.FindClosestNode(end_x, end_y);
  
}

float RoutePlanner::CalculateHValue(RouteModel::Node const *node) {  

  	return node->distance(*end_node);

}

void RoutePlanner::AddNeighbors(RouteModel::Node *current_node) {
  	if (current_node == start_node) {
    	current_node->visited = true;
    }
  
 	current_node->FindNeighbors();
  
	for (RouteModel::Node * node: current_node->neighbors) {
        node->parent = current_node;
        node->h_value = this->CalculateHValue(node);
        node->g_value = current_node->g_value + current_node->distance(*node);
        node->visited = true;
        open_list.push_back(node);
    }
      
}

RouteModel::Node *RoutePlanner::NextNode() {

  	std::sort(open_list.begin(), open_list.end(), [](auto const &a, auto const &b) {return (a->g_value + a->h_value) > (b->g_value + b->h_value) ;});

  	auto smallest_element = open_list.back();
  
  	open_list.pop_back();
  
  	return smallest_element;
  
}

std::vector<RouteModel::Node> RoutePlanner::ConstructFinalPath(RouteModel::Node *current_node) {
    // Create path_found vector
    distance = 0.0f;
    std::vector<RouteModel::Node> path_found;
	
  	while (current_node != start_node) {
    	distance += current_node->distance(*current_node->parent);
      	path_found.push_back(*current_node);
      	current_node = current_node->parent;
    }
  	
  	// Last push_back to include starting node
  	path_found.push_back(*current_node);
  
  	std::reverse(path_found.begin(), path_found.end());

    distance *= m_Model.MetricScale();
    return path_found;

}

void RoutePlanner::AStarSearch() {
  
    RouteModel::Node *current_node = nullptr;
    bool reached_goal = false;
  
  	this->AddNeighbors(start_node);
  	
    while (!open_list.empty()) {
      	current_node = this->NextNode();
      	if (current_node == end_node) {
            reached_goal = true;
      		break;
      		}
      
    	this->AddNeighbors(current_node);
      
    }
  
    if (reached_goal) {
        m_Model.path = this->ConstructFinalPath(current_node);
    } else {
        m_Model.path.clear();
        distance = 0.0f;
    }
   
}
