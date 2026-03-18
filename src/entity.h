#ifndef ENTITY_H
#define ENTITY_H

class Entity {
 public:
  enum class Direction { kUp, kDown, kLeft, kRight };

  Entity(int grid_width, int grid_height, float start_x, float start_y)
      : x(start_x),
        y(start_y),
        grid_width(grid_width),
        grid_height(grid_height) {}

  virtual ~Entity() = default;

  // Common properties shared by Pacman and Ghosts
  float x;
  float y;
  float speed{0.0f};
  Direction direction{Direction::kUp};
  bool alive{true};

 protected:
  int grid_width;
  int grid_height;
};

#endif