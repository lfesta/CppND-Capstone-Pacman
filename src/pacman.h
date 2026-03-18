#ifndef PACMAN_H
#define PACMAN_H

#include <vector>
#include "SDL.h"
#include "entity.h"

class Pacman : public Entity {
 public:
  using Direction = Entity::Direction;

  Pacman(int grid_width, int grid_height)
      : Entity(grid_width, grid_height, 13.0f, 21.0f) {
    direction = Direction::kRight;
    speed = 0.1f;
  }

  // Added map for the wall collisions
  void Update(const std::vector<std::vector<int>>& map); // Passed the map to the update to check if the pacman is hitting a wall or not.

  void GrowBody();
  bool PacmanCell(int x, int y);

  int size{1};
  std::vector<SDL_Point> body;

 private:
  void UpdateHead(const std::vector<std::vector<int>>& map); // Passed the map to the update to check if the pacman is hitting a wall or not.
  void UpdateBody(SDL_Point &current_cell, SDL_Point &prev_cell);

  // Added for wall collisions
  bool CanMove(int x, int y, const std::vector<std::vector<int>> &map);

  bool growing{false};
};

#endif