#include "ghost.h"
#include "astar.h"  // Include A* implementation
#include "maze.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

namespace {

constexpr float kNodeReachThreshold = 0.1f;
constexpr float kDecisionThreshold = 0.15f;
constexpr Uint32 kRespawnDelayMs = 1200;
constexpr float kHomeArrivalThreshold = 0.35f;
constexpr float kCruiseElroySpeed = 0.085f;
constexpr float kClydeDistanceThreshold = 64.0f;
constexpr int kElroyPelletThreshold = 20;
constexpr Uint32 kEatenPathUpdateInterval = 200;
constexpr Uint32 kNormalPathUpdateInterval = 1000;

float DistanceSquared(float ax, float ay, float bx, float by) {
  const float dx = ax - bx;
  const float dy = ay - by;
  return dx * dx + dy * dy;
}

}  // namespace

void Ghost::Update(float snake_x, float snake_y, Pacman::Direction snake_direction, float blinky_x, float blinky_y, const std::vector<std::vector<int>>& map, Uint32 current_time, GlobalGhostMode global_mode, int pellets_remaining) {
  if (eaten) {
    if (current_path.empty() || current_time - last_path_update > kEatenPathUpdateInterval) {
      const int ghost_cell_x = static_cast<int>(x);
      const int ghost_cell_y = static_cast<int>(y);
      current_path = AStar::FindPath(
          ghost_cell_x, ghost_cell_y,
          start_x, start_y,
          map, grid_width, grid_height
      );
      last_path_update = current_time;
    }

    const float home_center_x = start_x + 0.5f;
    const float home_center_y = start_y + 0.5f;

    if (current_path.empty()) {
      x = home_center_x;
      y = home_center_y;
      eaten = false;
      waiting_to_rejoin = true;
      respawn_ready_time = current_time + kRespawnDelayMs;
      can_be_destroyed = false;
      last_path_update = 0;
      return;
    }

    if (!current_path.empty()) {
      FollowPath(eaten_speed);
    }

    const float to_home_x = home_center_x - x;
    const float to_home_y = home_center_y - y;
    if (std::sqrt(to_home_x * to_home_x + to_home_y * to_home_y) < kHomeArrivalThreshold) {
      x = home_center_x;
      y = home_center_y;
      eaten = false;
      waiting_to_rejoin = true;
      respawn_ready_time = current_time + kRespawnDelayMs;
      can_be_destroyed = false;
      current_path.clear();
      last_path_update = 0;
    }
    return;
  }

  if (waiting_to_rejoin) {
    if (current_time < respawn_ready_time) {
      return;
    }
    waiting_to_rejoin = false;
  }

  // Update blinking logic
  UpdateBlinking(current_time);

  if (can_be_destroyed) {
    FollowFrightenedPath(snake_x, snake_y, map);
    return;
  }

  // Recalculate path once per second, or immediately if path is exhausted.
  if (current_path.empty() || current_time - last_path_update > kNormalPathUpdateInterval) {
    int ghost_cell_x = static_cast<int>(x);
    int ghost_cell_y = static_cast<int>(y);
    
    int target_cell_x = 0;
    int target_cell_y = 0;

    // Determine effective mode (Cruise Elroy overrides Scatter for Blinky)
    GlobalGhostMode local_mode = global_mode;
    if (color == GhostColor::kRed && pellets_remaining < kElroyPelletThreshold) {
        local_mode = GlobalGhostMode::kChase;
    }

    if (local_mode == GlobalGhostMode::kScatter) {
        // Scatter Targets (Home Corners)
        switch (color) {
            case GhostColor::kRed:    target_cell_x = grid_width - 2; target_cell_y = 0; break; // Top-Right
            case GhostColor::kPink:   target_cell_x = 1; target_cell_y = 0; break;              // Top-Left
            case GhostColor::kCyan:   target_cell_x = grid_width - 2; target_cell_y = grid_height - 1; break; // Bottom-Right
            case GhostColor::kOrange: target_cell_x = 1; target_cell_y = grid_height - 1; break;              // Bottom-Left
        }
    } else {
        // Chase Targets (Personalities)
        switch (color) {
            case GhostColor::kRed: // Blinky: Pac-Man
                target_cell_x = static_cast<int>(snake_x);
                target_cell_y = static_cast<int>(snake_y);
                break;
            case GhostColor::kPink: // Pinky: 4 tiles ahead
                target_cell_x = static_cast<int>(snake_x);
                target_cell_y = static_cast<int>(snake_y);
                switch (snake_direction) {
                    case Pacman::Direction::kUp:    target_cell_y -= 4; break;
                    case Pacman::Direction::kDown:  target_cell_y += 4; break;
                    case Pacman::Direction::kLeft:  target_cell_x -= 4; break;
                    case Pacman::Direction::kRight: target_cell_x += 4; break;
                }
                break;
            case GhostColor::kCyan: // Inky: Vector logic
                {
                    int pivot_x = static_cast<int>(snake_x);
                    int pivot_y = static_cast<int>(snake_y);
                    switch (snake_direction) {
                        case Pacman::Direction::kUp:    pivot_y -= 2; break;
                        case Pacman::Direction::kDown:  pivot_y += 2; break;
                        case Pacman::Direction::kLeft:  pivot_x -= 2; break;
                        case Pacman::Direction::kRight: pivot_x += 2; break;
                    }
                    int vec_x = pivot_x - static_cast<int>(blinky_x);
                    int vec_y = pivot_y - static_cast<int>(blinky_y);
                    target_cell_x = pivot_x + vec_x;
                    target_cell_y = pivot_y + vec_y;
                }
                break;
            case GhostColor::kOrange: // Clyde: Shy
                if (DistanceSquared(x, y, snake_x, snake_y) > kClydeDistanceThreshold) {
                    target_cell_x = static_cast<int>(snake_x);
                    target_cell_y = static_cast<int>(snake_y);
                } else {
                    target_cell_x = 1; target_cell_y = grid_height - 1; // Retreat to corner
                }
                break;
        }
    }

    // Find the closest valid grid cell to the calculated target
    // This handles cases where the target is out of bounds or inside a wall
    int clamped_x = std::max(0, std::min(target_cell_x, grid_width - 1));
    int clamped_y = std::max(0, std::min(target_cell_y, grid_height - 1));

    if (Maze::IsGhostTraversable(map[clamped_y][clamped_x])) {
        target_cell_x = clamped_x;
        target_cell_y = clamped_y;
    } else {
        bool found = false;
        int max_radius = std::max(grid_width, grid_height);
        for (int r = 1; r < max_radius && !found; ++r) {
            for (int dy = -r; dy <= r; ++dy) {
                for (int dx = -r; dx <= r; ++dx) {
                    if (std::abs(dx) != r && std::abs(dy) != r) continue;
                    int nx = clamped_x + dx;
                    int ny = clamped_y + dy;
                    if (nx >= 0 && nx < grid_width && ny >= 0 && ny < grid_height) {
                        if (Maze::IsGhostTraversable(map[ny][nx])) {
                            target_cell_x = nx;
                            target_cell_y = ny;
                            found = true;
                            break;
                        }
                    }
                }
                if (found) break;
            }
        }
    }

    // Call A* to find path
    current_path = AStar::FindPath(
        ghost_cell_x, ghost_cell_y,
        target_cell_x, target_cell_y,
        map, grid_width, grid_height
    );
    last_path_update = current_time;
  }

  // Cruise Elroy Speed Up
  float current_speed = speed;
  if (color == GhostColor::kRed && pellets_remaining < kElroyPelletThreshold && !can_be_destroyed) {
      current_speed = kCruiseElroySpeed;
  }

  // Follow the A* path
  FollowPath(current_speed);
}

void Ghost::MarkEaten() {
  eaten = true;
  waiting_to_rejoin = false;
  can_be_destroyed = false;
  temp_duration = 0.0f;
  dark_color = true;
  current_path.clear();
  last_path_update = 0;
}

void Ghost::ReverseDirection() {
    direction = OppositeDirection(direction);
}

void Ghost::FollowPath(float move_speed) {
  if (current_path.empty()) {
    return;
  }

  Node next_node = current_path[0];
  float target_x = next_node.x + 0.5f;
  float target_y = next_node.y + 0.5f;

  float dx = target_x - x;
  float dy = target_y - y;
  float distance = std::sqrt(dx * dx + dy * dy);

  if (distance > 0) {
    if (distance < move_speed) {
      x = target_x;
      y = target_y;
    } else {
      x += (dx / distance) * move_speed;
      y += (dy / distance) * move_speed;
    }
  }

  // Check if we have reached the target node's center
  float final_dx = target_x - x;
  float final_dy = target_y - y;
  if (final_dx * final_dx + final_dy * final_dy < 1e-6f) {
    current_path.erase(current_path.begin());
  }
}

void Ghost::FollowFrightenedPath(float snake_x, float snake_y, const std::vector<std::vector<int>> &map) {
  std::vector<Direction> legal_directions;
  for (Direction next_direction : {Direction::kUp, Direction::kDown, Direction::kLeft, Direction::kRight}) {
    if (CanMoveInDirection(next_direction, map, frightened_speed)) {
      legal_directions.push_back(next_direction);
    }
  }

  if (legal_directions.empty()) {
    return;
  }

  const Direction reverse_direction = OppositeDirection(direction);
  std::vector<Direction> preferred_directions;
  for (Direction next_direction : legal_directions) {
    if (next_direction != reverse_direction) {
      preferred_directions.push_back(next_direction);
    }
  }

  const bool can_keep_direction = CanMoveInDirection(direction, map, frightened_speed);
  const float cell_center_x = static_cast<float>(static_cast<int>(x)) + 0.5f;
  const float cell_center_y = static_cast<float>(static_cast<int>(y)) + 0.5f;
  const bool near_cell_center = std::sqrt(DistanceSquared(x, y, cell_center_x, cell_center_y)) < 0.2f;
  const bool should_choose_new_direction = !can_keep_direction || (near_cell_center && legal_directions.size() > 2);

  if (should_choose_new_direction) {
    const std::vector<Direction> &pool = preferred_directions.empty() ? legal_directions : preferred_directions;

    std::vector<Direction> farthest_directions;
    float farthest_distance = -1.0f;

    for (Direction candidate : pool) {
      float candidate_x = x;
      float candidate_y = y;
      switch (candidate) {
        case Direction::kUp:
          candidate_y -= 1.0f;
          break;
        case Direction::kDown:
          candidate_y += 1.0f;
          break;
        case Direction::kLeft:
          candidate_x -= 1.0f;
          break;
        case Direction::kRight:
          candidate_x += 1.0f;
          break;
      }

      const float distance = DistanceSquared(candidate_x, candidate_y, snake_x, snake_y);
      if (distance > farthest_distance + kDecisionThreshold) {
        farthest_distance = distance;
        farthest_directions.clear();
        farthest_directions.push_back(candidate);
      } else if (std::abs(distance - farthest_distance) <= kDecisionThreshold) {
        farthest_directions.push_back(candidate);
      }
    }

    if (!farthest_directions.empty()) {
      std::uniform_int_distribution<std::size_t> distribution(0, farthest_directions.size() - 1);
      direction = farthest_directions[distribution(engine)];
    }
  }

  if (CanMoveInDirection(direction, map, frightened_speed)) {
    MoveInDirection(direction, frightened_speed);
  }
}

bool Ghost::CanMoveInDirection(Direction next_direction, const std::vector<std::vector<int>> &map, float move_step) const {
  float candidate_x = x;
  float candidate_y = y;

  switch (next_direction) {
    case Direction::kUp:
      candidate_y -= move_step;
      break;
    case Direction::kDown:
      candidate_y += move_step;
      break;
    case Direction::kLeft:
      candidate_x -= move_step;
      break;
    case Direction::kRight:
      candidate_x += move_step;
      break;
  }

  // Wrap around logic for the map edges (Tunneling)
  if (candidate_x < 0) {
    candidate_x = static_cast<float>(grid_width - 1);
  } else if (candidate_x >= grid_width) {
    candidate_x = 0.0f;
  }

  const int map_x = static_cast<int>(candidate_x);
  const int map_y = static_cast<int>(candidate_y);

  if (map_x < 0 || map_y < 0 || map_x >= grid_width || map_y >= grid_height) {
    return false;
  }

  return Maze::IsGhostTraversable(map[map_y][map_x]);
}

void Ghost::MoveInDirection(Direction next_direction, float move_step) {
  switch (next_direction) {
    case Direction::kUp:
      y -= move_step;
      break;
    case Direction::kDown:
      y += move_step;
      break;
    case Direction::kLeft:
      x -= move_step;
      break;
    case Direction::kRight:
      x += move_step;
      break;
  }

  // Wrap around logic for the map edges (Tunneling)
  if (x < 0) {
    x = static_cast<float>(grid_width - 1);
  } else if (x >= grid_width) {
    x = 0.0f;
  }
}

Ghost::Direction Ghost::OppositeDirection(Direction input_direction) const {
  switch (input_direction) {
    case Direction::kUp:
      return Direction::kDown;
    case Direction::kDown:
      return Direction::kUp;
    case Direction::kLeft:
      return Direction::kRight;
    case Direction::kRight:
      return Direction::kLeft;
  }

  return Direction::kUp;
}

void Ghost::UpdateBlinking(Uint32 current_time) {
  if (!can_be_destroyed) {
    temp_duration = 0.0f;
    last_blink_update = current_time;
    return;
  }

  if (last_blink_update == 0) {
    last_blink_update = current_time;
    return;
  }

  float delta_ms = static_cast<float>(current_time - last_blink_update);
  last_blink_update = current_time;

  temp_duration += delta_ms;

  // Toggle color every 200ms
  constexpr float kBlinkInterval = 200.0f;
  int interval_count = static_cast<int>(temp_duration / kBlinkInterval);
  dark_color = (interval_count % 2 == 0);

  if (temp_duration >= blink_duration) {
    can_be_destroyed = false;
    temp_duration = 0.0f;
    dark_color = true;
  }
}
