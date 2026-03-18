#include "controller.h"
#include <iostream>
#include "SDL.h"
#include "pacman.h"

void Controller::ChangeDirection(Pacman &pacman, Pacman::Direction input,
                                 Pacman::Direction opposite) const {
  if (pacman.direction != opposite || pacman.size == 1) pacman.direction = input;
  return;
}

void Controller::HandleInput(bool &running, Pacman &pacman, bool &paused, bool &restart) const {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) {
      running = false;
    } else if (e.type == SDL_KEYDOWN) {
      switch (e.key.keysym.sym) {
        case SDLK_UP:
          ChangeDirection(pacman, Pacman::Direction::kUp,
                          Pacman::Direction::kDown);
          break;

        case SDLK_DOWN:
          ChangeDirection(pacman, Pacman::Direction::kDown,
                          Pacman::Direction::kUp);
          break;

        case SDLK_LEFT:
          ChangeDirection(pacman, Pacman::Direction::kLeft,
                          Pacman::Direction::kRight);
          break;

        case SDLK_RIGHT:
          ChangeDirection(pacman, Pacman::Direction::kRight,
                          Pacman::Direction::kLeft);
          break;

        case SDLK_p:
          paused = !paused;
          break;

        case SDLK_r:
          restart = true;
          break;
      }
    }
  }
}

void Controller::HandleInputName(bool &running, std::string &name, bool &start_game) const {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) {
      running = false;
    } else if (e.type == SDL_KEYDOWN) {
      if (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_KP_ENTER) {
        start_game = true;
      } else if (e.key.keysym.sym == SDLK_BACKSPACE && !name.empty()) {
        name.pop_back();
      }
    } else if (e.type == SDL_TEXTINPUT) {
      // Append character if name isn't too long
      if (name.length() < 15) name += e.text.text;
    }
  }
}

void Controller::HandleInputGameOver(bool &quit, bool &play_again) const {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) {
      quit = true;
    } else if (e.type == SDL_KEYDOWN) {
      if (e.key.keysym.sym == SDLK_RETURN || e.key.keysym.sym == SDLK_KP_ENTER) {
        play_again = true;
      } else if (e.key.keysym.sym == SDLK_ESCAPE) {
        quit = true;
      }
    }
  }
}