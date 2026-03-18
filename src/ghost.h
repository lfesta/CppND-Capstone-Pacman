// #ifndef GHOST_H
// #define GHOST_H

// #include <vector>
// #include "SDL.h"

// class Ghost {
//  public:
//   enum class Direction { kUp, kDown, kLeft, kRight };

//   Ghost(int grid_width, int grid_height, int initial_x, int initial_y)
//       : grid_width(grid_width),
//         grid_height(grid_height),
//         pos_x(initial_x),
//         pos_y(initial_y) {}

//   // void Update();
//   // added map for the A* algorithm
//   void Update(int snake_x, int snake_y);

//   bool GhostCell(int x, int y);

//   Direction direction = Direction::kUp;

//   float speed{0.0f}; //0.075f
//   int size{1};
//   bool alive{true};
//   bool can_be_destroyed{false}; // This defines when the ghost can be destroyed
//   float pos_x;
//   float pos_y;

//   // New variables for blinking
//   float blink_duration{600.0f};  // Time left for blinking, the number is updated at each frame
//   float temp_duration{0.0f};     // Tracks the blinking for each ghost
//   bool dark_color{true};         // Stores the color information during the blinking

//   std::vector<SDL_Point> body;

//  private:
//   void UpdateGhost(int snake_x, int snake_y); // Pass snake's position

//   int grid_width;
//   int grid_height;
// };

// #endif

#ifndef GHOST_H
#define GHOST_H

#include <random>
#include <vector>
#include "SDL.h"
#include "astar.h"  // Include A* header
#include "pacman.h"
#include "entity.h"

struct Node;          // forward if needed, or include astar.h

enum class GlobalGhostMode { kScatter, kChase };

enum class GhostColor { kRed, kPink, kCyan, kOrange }; // Different colors for the ghosts

class Ghost : public Entity {
 public:
  using Direction = Entity::Direction;

  Ghost(int grid_width, int grid_height, int initial_x, int initial_y, GhostColor color)
      : Entity(grid_width, grid_height, static_cast<float>(initial_x), static_cast<float>(initial_y)),
        color(color),
        start_x(initial_x),
        start_y(initial_y) {
    speed = 0.075f;
  }

  // Update now uses the map for A* pathfinding
  void Update(float snake_x, float snake_y, Pacman::Direction snake_direction, float blinky_x, float blinky_y, const std::vector<std::vector<int>>& map, Uint32 current_time, GlobalGhostMode global_mode, int pellets_remaining);
  void MarkEaten();
  bool IsEaten() const { return eaten; }
  void ReverseDirection();

  // Removed GhostCell (not needed for A*)
  // Direction direction = Direction::kUp; // Inherited
  // float speed{0.075f};  // Inherited
  
  float frightened_speed{0.05f};
  float eaten_speed{0.15f};
  // bool alive{true}; // Inherited
  bool can_be_destroyed{false};
  // float pos_x; // Inherited as x
  // float pos_y; // Inherited as y
  
  GhostColor color;

  // Blinking variables
  float blink_duration{10000.0f};  // Total frightened time in ms
  float temp_duration{0.0f};       // Accumulated frightened time in ms
  bool dark_color{true};

 private:
  void FollowPath(float move_speed);  // New method to follow A* path
  void FollowFrightenedPath(float snake_x, float snake_y, const std::vector<std::vector<int>> &map);
  void UpdateBlinking(Uint32 current_time);
  bool CanMoveInDirection(Direction next_direction, const std::vector<std::vector<int>> &map, float move_step) const;
  void MoveInDirection(Direction next_direction, float move_step);
  Direction OppositeDirection(Direction input_direction) const;

  std::vector<Node> current_path;  // Stores the A* path
  Uint32 last_path_update{0};      // Tracks time since last A* call
  Uint32 last_blink_update{0};     // Tracks time since last blink update
  Uint32 respawn_ready_time{0};
  std::mt19937 engine{std::random_device{}()};
  bool eaten{false};
  bool waiting_to_rejoin{false};
  int start_x;
  int start_y;
};

#endif
