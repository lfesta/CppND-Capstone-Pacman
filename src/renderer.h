#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include <memory> 

#include "SDL.h"
#include "pacman.h"
#include "ghost.h"

class Renderer {
 public:
  Renderer(const std::size_t screen_width, const std::size_t screen_height,
           const std::size_t grid_width, const std::size_t grid_height);
  ~Renderer();

  // Rule of 5: Delete copy and move operations to prevent double-free of SDL resources
  Renderer(const Renderer &) = delete;
  Renderer &operator=(const Renderer &) = delete;
  Renderer(Renderer &&) = delete;
  Renderer &operator=(Renderer &&) = delete;

  void Render(Pacman const &pacman, const std::vector<SDL_Point> &foods, const std::vector<std::shared_ptr<Ghost>> &ghosts, const std::vector<std::vector<int>> &map, const std::vector<SDL_Point> &pellets, bool paused);
  void UpdateWindowTitle(int score, int high_score, int fps);
  void UpdateWindowTitleInput(std::string const &name);
  void RenderStartScreen(std::string const &name);
  void RenderGameOverScreen(int score, const std::vector<std::string> &high_scores);

  bool dark_color{true};

 private:
  void RenderGhostShape(const Ghost &ghost, const SDL_Rect &block);
  void RenderPacman(const Pacman &pacman, const SDL_Rect &block);

  SDL_Window *sdl_window;
  SDL_Renderer *sdl_renderer;

  const std::size_t screen_width;
  const std::size_t screen_height;
  const std::size_t grid_width;
  const std::size_t grid_height;
};

#endif
