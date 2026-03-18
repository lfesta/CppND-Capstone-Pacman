#ifndef MAZE_H
#define MAZE_H

#include <vector>

namespace Maze {

constexpr int kPath = 0;
constexpr int kWall = 1;
constexpr int kGhostGate = 2;
constexpr int kPellet = 3;

inline bool IsPlayerTraversable(int tile) {
  return tile == kPath || tile == kPellet;
}

inline bool IsGhostTraversable(int tile) {
  return tile == kPath || tile == kPellet || tile == kGhostGate;
}

}  // namespace Maze

#endif
