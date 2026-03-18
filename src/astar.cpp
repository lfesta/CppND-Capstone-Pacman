// #include "astar.h"
// #include <algorithm>

// std::vector<Node> AStar::FindPath(int start_x, int start_y, int target_x, int target_y,
//                                   const std::vector<std::vector<int>>& map,
//                                   int grid_width, int grid_height) {
//   std::priority_queue<Node> open_list;
//   std::vector<Node> closed_list;
//   std::vector<Node> path;

//   Node start_node(start_x, start_y);
//   start_node.g_cost = 0;
//   start_node.h_cost = Heuristic(start_x, start_y, target_x, target_y);
//   open_list.push(start_node);

//   while (!open_list.empty()) {
//     Node current_node = open_list.top();
//     open_list.pop();

//     if (current_node.x == target_x && current_node.y == target_y) {
//       // Reconstruct path
//       Node* node = &current_node;
//       while (node != nullptr) {
//         path.push_back(*node);
//         node = node->parent;
//       }
//       std::reverse(path.begin(), path.end());
//       return path;
//     }

//     const std::vector<std::pair<int, int>> directions = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
//     for (const auto& dir : directions) {
//       int new_x = current_node.x + dir.first;
//       int new_y = current_node.y + dir.second;

//       // Check bounds and walls
//       if (new_x < 0 || new_y < 0 || new_x >= grid_width || new_y >= grid_height ||
//           map[new_y][new_x] == 1) {
//         continue;
//       }

//       Node neighbor(new_x, new_y, new Node(current_node));
//       neighbor.g_cost = current_node.g_cost + 1;
//       neighbor.h_cost = Heuristic(new_x, new_y, target_x, target_y);

//       bool in_closed = std::any_of(
//           closed_list.begin(), closed_list.end(),
//           [&](const Node& n) { return n.x == new_x && n.y == new_y; });
//       if (!in_closed) {
//         open_list.push(neighbor);
//       }
//     }

//     closed_list.push_back(current_node);
//   }

//   return path; // Empty if no path
// }

#include "astar.h"
#include "maze.h"
#include <algorithm>
#include <limits>
#include <queue>
#include <vector>

namespace {

struct OpenEntry {
    int index;
    float f_cost;
};

struct CompareOpenEntry {
    bool operator()(const OpenEntry &a, const OpenEntry &b) const {
        return a.f_cost > b.f_cost;
    }
};

}  // namespace


std::vector<Node> AStar::FindPath(int start_x, int start_y, int target_x, int target_y,
                                  const std::vector<std::vector<int>>& map,
                                  int grid_width, int grid_height) {
    std::vector<Node> path;

    if (grid_width <= 0 || grid_height <= 0) {
        return path;
    }

    auto in_bounds = [&](int x, int y) {
        return x >= 0 && y >= 0 && x < grid_width && y < grid_height;
    };

    if (!in_bounds(start_x, start_y) || !in_bounds(target_x, target_y)) {
        return path;
    }

    auto to_index = [&](int x, int y) {
        return y * grid_width + x;
    };

    auto from_index = [&](int index) {
        int y = index / grid_width;
        int x = index % grid_width;
        return Node{x, y};
    };

    const int node_count = grid_width * grid_height;
    const int start_index = to_index(start_x, start_y);
    const int target_index = to_index(target_x, target_y);

    std::vector<float> g_cost(node_count, std::numeric_limits<float>::max());
    std::vector<int> came_from(node_count, -1);
    std::vector<bool> closed(node_count, false);

    std::priority_queue<OpenEntry, std::vector<OpenEntry>, CompareOpenEntry> open_list;

    g_cost[start_index] = 0.0f;
    open_list.push(OpenEntry{start_index, Heuristic(start_x, start_y, target_x, target_y)});

    const std::vector<std::pair<int, int>> directions{{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    while (!open_list.empty()) {
        OpenEntry current_entry = open_list.top();
        open_list.pop();

        const int current_index = current_entry.index;
        if (closed[current_index]) {
            continue;
        }
        closed[current_index] = true;

        if (current_index == target_index) {
            int current = target_index;
            while (current != -1) {
                path.push_back(from_index(current));
                current = came_from[current];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        Node current_node = from_index(current_index);
        for (const auto &dir : directions) {
            const int new_x = current_node.x + dir.first;
            const int new_y = current_node.y + dir.second;

            if (!in_bounds(new_x, new_y) || !Maze::IsGhostTraversable(map[new_y][new_x])) {
                continue;
            }

            const int neighbor_index = to_index(new_x, new_y);
            if (closed[neighbor_index]) {
                continue;
            }

            const float tentative_g_cost = g_cost[current_index] + 1.0f;
            if (tentative_g_cost < g_cost[neighbor_index]) {
                g_cost[neighbor_index] = tentative_g_cost;
                came_from[neighbor_index] = current_index;
                const float f_cost = tentative_g_cost + Heuristic(new_x, new_y, target_x, target_y);
                open_list.push(OpenEntry{neighbor_index, f_cost});
            }
        }
    }

    return path;
}
