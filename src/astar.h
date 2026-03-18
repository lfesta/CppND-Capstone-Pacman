// #ifndef ASTAR_H
// #define ASTAR_H

// #include <vector>
// #include <cmath>
// #include <queue>
// #include "SDL.h"

// struct Node {
//   int x, y;
//   float g_cost, h_cost;
//   Node* parent;

//   Node(int x, int y, Node* parent = nullptr)
//       : x(x), y(y), g_cost(0), h_cost(0), parent(parent) {}

//   float f_cost() const { return g_cost + h_cost; }
//   bool operator<(const Node& other) const { return f_cost() > other.f_cost(); }
// };

// class AStar {
//  public:
//   // Calculate path from (start_x, start_y) to (target_x, target_y) using the map
//   static std::vector<Node> FindPath(int start_x, int start_y,
//                                     int target_x, int target_y,
//                                     const std::vector<std::vector<int>>& map,
//                                     int grid_width, int grid_height);

//  private:
//   // Heuristic function (Euclidean distance)
//   static float Heuristic(int x1, int y1, int x2, int y2) {
//     int dx = x2 - x1;
//     int dy = y2 - y1;
//     return std::sqrt(dx * dx + dy * dy);
//   }
// };

// #endif

// astar.h

#ifndef ASTAR_H
#define ASTAR_H

#include <vector>
#include <cmath>
#include <limits>

struct Node {
  int x, y;
  float g_cost = std::numeric_limits<float>::max();
  float h_cost = 0;

  // Default constructor and value constructor combined
  Node(int x = 0, int y = 0) : x(x), y(y) {}

  float f_cost() const { return g_cost + h_cost; }
};

// A comparator struct to correctly sort Node pointers in the priority queue
struct CompareNodes {
    bool operator()(const Node* a, const Node* b) const {
        return a->f_cost() > b->f_cost();
    }
};

class AStar {
 public:
  // This function signature remains the same
  static std::vector<Node> FindPath(int start_x, int start_y,
                                    int target_x, int target_y,
                                    const std::vector<std::vector<int>>& map,
                                    int grid_width, int grid_height);

 private:
  // This function signature also remains the same
  static float Heuristic(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
  }
};

#endif
