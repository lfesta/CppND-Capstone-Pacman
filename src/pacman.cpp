#include "pacman.h"
#include <cmath>
#include <iostream>
#include "maze.h"

// Added map for the collision with walls
void Pacman::Update(const std::vector<std::vector<int>>& map) {
  SDL_Point prev_cell{
      static_cast<int>(x),
      static_cast<int>(y)};  // We first capture the head's cell before updating.
  UpdateHead(map);
  SDL_Point current_cell{
      static_cast<int>(x),
      static_cast<int>(y)};  // Capture the head's cell after updating.

  // Update all of the body vector items if the snake head has moved to a new
  // cell.
  if (current_cell.x != prev_cell.x || current_cell.y != prev_cell.y) {
    UpdateBody(current_cell, prev_cell);
  }
}

// Logic added to check if the pacman is going to collide with a wall
// and either allowing or blocking the movement
bool Pacman::CanMove(int x, int y, const std::vector<std::vector<int>>& map) {
  if (x < 0 || y < 0 || x >= grid_width || y >= grid_height) {
    return false;  // Out of bounds
  }
  return Maze::IsPlayerTraversable(map[y][x]);
}

// Added map for the collision with walls
void Pacman::UpdateHead(const std::vector<std::vector<int>>& map) {
  // Added for the wall collision logic
  float new_head_x = x;
  float new_head_y = y;


  switch (direction) {
    case Direction::kUp:
      new_head_y -= speed;
      break;

    case Direction::kDown:
      new_head_y += speed;
      break;

    case Direction::kLeft:
      new_head_x -= speed;
      break;

    case Direction::kRight:
      new_head_x += speed;
      break;
  }

  // Wrap around logic for the map edges (Tunneling)
  if (new_head_x < 0) {
    new_head_x = static_cast<float>(grid_width - 1);
  } else if (new_head_x >= grid_width) {
    new_head_x = 0.0f;
  }

  // Check if the new position crosses into a new cell
  int new_cell_x = static_cast<int>(new_head_x);
  int new_cell_y = static_cast<int>(new_head_y);
  int old_cell_x = static_cast<int>(x);
  int old_cell_y = static_cast<int>(y);

  // Logic for the update the new positions and old positions are checked
  if ( new_cell_x != old_cell_x || new_cell_y != old_cell_y ) {
    if(!CanMove(new_cell_x, new_cell_y, map)) {
      // Revert to old position if movement is blocked
      new_head_x = x;
      new_head_y = y;
    }
  }

  // Update head position
  x = new_head_x;
  y = new_head_y;
}

void Pacman::UpdateBody(SDL_Point &current_head_cell, SDL_Point &prev_head_cell) {
  // Add previous head location to vector
  body.push_back(prev_head_cell);

  if (!growing) {
    // Remove the tail from the vector.
    body.erase(body.begin());
  } else {
    growing = false;
    size++;
  }

  // Check if the snake has died.
  for (auto const &item : body) {
    if (current_head_cell.x == item.x && current_head_cell.y == item.y) {
      alive = false;
    }
  }
}

void Pacman::GrowBody() { growing = true; }

// Inefficient method to check if cell is occupied by snake.
bool Pacman::PacmanCell(int x, int y) {
  if (x == static_cast<int>(this->x) && y == static_cast<int>(this->y)) {
    return true;
  }
  for (auto const &item : body) {
    if (x == item.x && y == item.y) {
      return true;
    }
  }
  return false;
}