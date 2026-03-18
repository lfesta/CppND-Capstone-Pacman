#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "pacman.h"
#include <string>

class Controller {
 public:
  void HandleInput(bool &running, Pacman &pacman, bool &paused, bool &restart) const;
  void HandleInputName(bool &running, std::string &name, bool &start_game) const;
  void HandleInputGameOver(bool &quit, bool &play_again) const;

 private:
  void ChangeDirection(Pacman &pacman, Pacman::Direction input,
                       Pacman::Direction opposite) const;
};

#endif