#include "renderer.h"
#include "text_renderer.h"
#include <iostream>
#include <string>
#include <cmath>
#include "maze.h"

Renderer::Renderer(const std::size_t screen_width,
                   const std::size_t screen_height,
                   const std::size_t grid_width, const std::size_t grid_height)
    : screen_width(screen_width),
      screen_height(screen_height),
      grid_width(grid_width),
      grid_height(grid_height) {
  // Initialize SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cerr << "SDL could not initialize.\n";
    std::cerr << "SDL_Error: " << SDL_GetError() << "\n";
  }

  // Create Window
  sdl_window = SDL_CreateWindow("Pacman Game", SDL_WINDOWPOS_CENTERED,
                                SDL_WINDOWPOS_CENTERED, screen_width,
                                screen_height, SDL_WINDOW_SHOWN);

  if (nullptr == sdl_window) {
    std::cerr << "Window could not be created.\n";
    std::cerr << " SDL_Error: " << SDL_GetError() << "\n";
  }

  // Create renderer
  sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
  if (nullptr == sdl_renderer) {
    std::cerr << "Renderer could not be created.\n";
    std::cerr << "SDL_Error: " << SDL_GetError() << "\n";
  }
}

Renderer::~Renderer() {
  SDL_DestroyRenderer(sdl_renderer);
  SDL_DestroyWindow(sdl_window);
  SDL_Quit();
}

void Renderer::Render(Pacman const &pacman, const std::vector<SDL_Point> &foods, const std::vector<std::shared_ptr<Ghost>> &ghosts, const std::vector<std::vector<int>> &map, const std::vector<SDL_Point> &pellets, bool paused) {
  SDL_Rect block;
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;

  // Clear screen
  SDL_SetRenderDrawColor(sdl_renderer, 0x1E, 0x1E, 0x1E, 0xFF);
  SDL_RenderClear(sdl_renderer);
  
  SDL_SetRenderDrawBlendMode(sdl_renderer, SDL_BLENDMODE_BLEND);

  // Render the map
  for (std::size_t y = 0; y < map.size(); ++y) {
    for (std::size_t x = 0; x < map[y].size(); ++x) {
      block.x = x * block.w;
      block.y = y * block.h;

      if (map[y][x] == Maze::kWall) {
        // Wall (draw blue)
        SDL_SetRenderDrawColor(sdl_renderer, 0x00, 0x00, 0xFF, 0xFF);
        SDL_RenderFillRect(sdl_renderer, &block);
      } else if (map[y][x] == Maze::kGhostGate) {
        // Ghost Gate (draw transparent blue)
        SDL_SetRenderDrawColor(sdl_renderer, 0x00, 0x00, 0xFF, 0x80); // 0x80 is 50% transparent
        SDL_RenderFillRect(sdl_renderer, &block);
      } 
      else {
        // Path (leave as black)
        SDL_SetRenderDrawColor(sdl_renderer, 0x00, 0x00, 0x00, 0xFF);
        SDL_RenderFillRect(sdl_renderer, &block);
      }
    }
  }

  // Rendering of the pellets
  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xFF, 0x00, 0xFF); // Yellow
  for (const auto& pellet : pellets) {
    int dot_size = 4; // Size of the pellet dot
    block.w = dot_size;
    block.h = dot_size;
    block.x = (pellet.x * (screen_width / grid_width)) + ((screen_width / grid_width) - dot_size) / 2;
    block.y = (pellet.y * (screen_height / grid_height)) + ((screen_height / grid_height) - dot_size) / 2;
    SDL_RenderFillRect(sdl_renderer, &block);
  }
  
  // Reset block size for other elements
  block.w = screen_width / grid_width;
  block.h = screen_height / grid_height;

  // Render food
  // SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xCC, 0x00, 0xFF);
  // block.x = food.x * block.w;
  // block.y = food.y * block.h;
  // SDL_RenderFillRect(sdl_renderer, &block);

  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xCC, 0x00, 0xFF);
    for (const auto& food_item : foods) {
        block.x = food_item.x * block.w;
        block.y = food_item.y * block.h;
        SDL_RenderFillRect(sdl_renderer, &block);
    }

  // Render snake's body
  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
  for (SDL_Point const &point : pacman.body) {
    block.x = point.x * block.w;
    block.y = point.y * block.h;
    SDL_RenderFillRect(sdl_renderer, &block);
  }

  // Render snake's head
  block.x = static_cast<int>(pacman.x) * block.w;
  block.y = static_cast<int>(pacman.y) * block.h;
  if (pacman.alive) {
    RenderPacman(pacman, block);
  } else {
    SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0x00, 0x00, 0xFF);
    SDL_RenderFillRect(sdl_renderer, &block);
  }

  // Render ghost
  for (const auto &ghost : ghosts) {
    block.x = static_cast<int>(ghost->x) * block.w;
    block.y = static_cast<int>(ghost->y) * block.h;

    if (ghost->alive) {
      Uint8 r = 255;
      Uint8 g = 0;
      Uint8 b = 0;
      switch (ghost->color) {
        case GhostColor::kRed:
          r = 255;
          g = 0;
          b = 0;
          break;
        case GhostColor::kPink:
          r = 255;
          g = 184;
          b = 222;
          break;
        case GhostColor::kCyan:
          r = 0;
          g = 255;
          b = 255;
          break;
        case GhostColor::kOrange:
          r = 255;
          g = 184;
          b = 82;
          break;
      }

      Uint8 alpha = 255;
      if (ghost->can_be_destroyed && !ghost->IsEaten()) {
        if (!ghost->dark_color) {
          r = static_cast<Uint8>(r * 0.75f);
          g = static_cast<Uint8>(g * 0.75f);
          b = static_cast<Uint8>(b * 0.75f);
        }
        alpha = 220;
      }

      SDL_SetRenderDrawColor(sdl_renderer, r, g, b, alpha);
    } else {
      SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0x00, 0x00, 0x00);  // Transparent if dead
    }
    // SDL_RenderFillRect(sdl_renderer, &block);
    RenderGhostShape(*ghost, block);
  }

  if (paused) {
    int scale = 4;
    std::string text = "PAUSED";
    int text_width = text.length() * 6 * scale;
    int text_x = (screen_width - text_width) / 2;
    TextRenderer::DrawText(sdl_renderer, text_x, screen_height / 2, text, scale, {255, 255, 255, 255});
  }

  // Update Screen
  SDL_RenderPresent(sdl_renderer);
}

void Renderer::RenderGhostShape(const Ghost &ghost, const SDL_Rect &block) {
    if (ghost.IsEaten()) {
        SDL_SetRenderDrawColor(sdl_renderer, 255, 255, 255, 255);
        SDL_Rect eye_white_l = {block.x + block.w / 5, block.y + block.h / 4, block.w / 4, block.h / 3};
        SDL_Rect eye_white_r = {block.x + block.w - (block.w / 5) - (block.w / 4), block.y + block.h / 4, block.w / 4, block.h / 3};
        SDL_RenderFillRect(sdl_renderer, &eye_white_l);
        SDL_RenderFillRect(sdl_renderer, &eye_white_r);

        SDL_SetRenderDrawColor(sdl_renderer, 0, 0, 255, 255);
        SDL_Rect pupil_l = {eye_white_l.x + eye_white_l.w / 4, eye_white_l.y + eye_white_l.h / 4, eye_white_l.w / 2, eye_white_l.h / 2};
        SDL_Rect pupil_r = {eye_white_r.x + eye_white_r.w / 4, eye_white_r.y + eye_white_r.h / 4, eye_white_r.w / 2, eye_white_r.h / 2};
        SDL_RenderFillRect(sdl_renderer, &pupil_l);
        SDL_RenderFillRect(sdl_renderer, &pupil_r);
        return;
    }

    // A temp variable to hold the ghost's body color
    Uint8 r, g, b, a;
    SDL_GetRenderDrawColor(sdl_renderer, &r, &g, &b, &a);

    // Main body (a rectangle for the torso)
    SDL_Rect body = {block.x, block.y + block.h / 4, block.w, block.h / 2};
    SDL_RenderFillRect(sdl_renderer, &body);

    // Head (a slightly wider rectangle on top to fake a curve)
    SDL_Rect head = {block.x + block.w / 8, block.y, block.w * 3 / 4, block.h / 2};
    SDL_RenderFillRect(sdl_renderer, &head);

    // Wavy bottom (three small rectangles at the base)
    int segment_w = block.w / 3;
    SDL_Rect bottom1 = {block.x, block.y + block.h * 3 / 4, segment_w, block.h / 4};
    SDL_Rect bottom2 = {block.x + segment_w, block.y + block.h - block.h / 8, segment_w, block.h / 8};
    SDL_Rect bottom3 = {block.x + segment_w * 2, block.y + block.h * 3 / 4, segment_w, block.h / 4};
    SDL_RenderFillRect(sdl_renderer, &bottom1);
    SDL_RenderFillRect(sdl_renderer, &bottom2);
    SDL_RenderFillRect(sdl_renderer, &bottom3);

    // Eyes are only drawn if the ghost is not vulnerable
    if (!ghost.can_be_destroyed) {
        // Whites of the eyes
        SDL_SetRenderDrawColor(sdl_renderer, 255, 255, 255, 255);
        SDL_Rect eye_white_l = {block.x + block.w / 5, block.y + block.h / 4, block.w / 4, block.h / 3};
        SDL_Rect eye_white_r = {block.x + block.w - (block.w / 5) - (block.w / 4), block.y + block.h / 4, block.w / 4, block.h / 3};
        SDL_RenderFillRect(sdl_renderer, &eye_white_l);
        SDL_RenderFillRect(sdl_renderer, &eye_white_r);

        // Pupils
        SDL_SetRenderDrawColor(sdl_renderer, 0, 0, 100, 255);
        SDL_Rect pupil_l = {eye_white_l.x + eye_white_l.w / 4, eye_white_l.y + eye_white_l.h / 4, eye_white_l.w / 2, eye_white_l.h / 2};
        SDL_Rect pupil_r = {eye_white_r.x + eye_white_r.w / 4, eye_white_r.y + eye_white_r.h / 4, eye_white_r.w / 2, eye_white_r.h / 2};
        SDL_RenderFillRect(sdl_renderer, &pupil_l);
        SDL_RenderFillRect(sdl_renderer, &pupil_r);
    }
}

void Renderer::RenderPacman(const Pacman &pacman, const SDL_Rect &block) {
  int cx = block.x + block.w / 2;
  int cy = block.y + block.h / 2;
  int radius = block.w / 2;

  SDL_SetRenderDrawColor(sdl_renderer, 0xFF, 0xFF, 0x00, 0xFF); // Yellow

  // Mouth animation
  Uint32 ticks = SDL_GetTicks();
  float phase = (ticks % 300) / 300.0f; // 0.0 to 1.0
  float open_factor = (phase < 0.5f) ? (phase * 2.0f) : ((1.0f - phase) * 2.0f);
  float half_mouth_angle = open_factor * (3.14159265f / 4.0f); // Max 45 degrees opening

  float rotation = 0.0f;
  switch (pacman.direction) {
    case Pacman::Direction::kRight: rotation = 0.0f; break;
    case Pacman::Direction::kDown:  rotation = 3.14159265f / 2.0f; break;
    case Pacman::Direction::kLeft:  rotation = 3.14159265f; break;
    case Pacman::Direction::kUp:    rotation = -3.14159265f / 2.0f; break;
  }

  for (int w = -radius; w < radius; w++) {
    for (int h = -radius; h < radius; h++) {
      if (w * w + h * h > radius * radius) continue;

      float angle = std::atan2(static_cast<float>(h), static_cast<float>(w));
      
      // Rotate angle to be relative to direction 0 (Right)
      float relative_angle = angle - rotation;
      
      // Normalize to [-PI, PI]
      while (relative_angle <= -3.14159265f) relative_angle += 2.0f * 3.14159265f;
      while (relative_angle > 3.14159265f) relative_angle -= 2.0f * 3.14159265f;

      if (std::abs(relative_angle) > half_mouth_angle) {
        SDL_RenderDrawPoint(sdl_renderer, cx + w, cy + h);
      }
    }
  }
}

void Renderer::UpdateWindowTitle(int score, int high_score, int fps) {
  std::string title{"Score: " + std::to_string(score) +
                    "  High Score: " + std::to_string(high_score) +
                    "  FPS: " + std::to_string(fps)};
  SDL_SetWindowTitle(sdl_window, title.c_str());
}

void Renderer::UpdateWindowTitleInput(std::string const &name) {
  std::string title = "Enter Name: " + name + "  [Press Enter to Start]";
  SDL_SetWindowTitle(sdl_window, title.c_str());
}

void Renderer::RenderStartScreen(std::string const &name) {
  SDL_SetRenderDrawColor(sdl_renderer, 0x1E, 0x1E, 0x1E, 0xFF);
  SDL_RenderClear(sdl_renderer);

  // Draw Title "PACMAN"
  int title_scale = 8;
  int title_width = 6 * 6 * title_scale; // 6 chars * 6 width * scale
  int title_x = (screen_width - title_width) / 2;
  int title_y = screen_height / 4;
  TextRenderer::DrawText(sdl_renderer, title_x, title_y, "PACMAN", title_scale, {255, 255, 0, 255});

  // Draw Input Prompt
  int text_scale = 3;
  std::string prompt = "ENTER NAME: " + name;
  int prompt_x = (screen_width - (prompt.length() * 6 * text_scale)) / 2;
  TextRenderer::DrawText(sdl_renderer, prompt_x, screen_height / 2, prompt, text_scale, {255, 255, 255, 255});

  // Draw Instructions
  std::string instructions = "P: PAUSE   R: RESTART";
  int instr_scale = 2;
  int instr_x = (screen_width - (instructions.length() * 6 * instr_scale)) / 2;
  TextRenderer::DrawText(sdl_renderer, instr_x, screen_height - 60, instructions, instr_scale, {200, 200, 200, 255});

  SDL_RenderPresent(sdl_renderer);
}

void Renderer::RenderGameOverScreen(int score, const std::vector<std::string> &high_scores) {
  SDL_SetRenderDrawColor(sdl_renderer, 0x1E, 0x1E, 0x1E, 0xFF);
  SDL_RenderClear(sdl_renderer);

  int center_x = screen_width / 2;

  // GAME OVER
  int title_scale = 8;
  std::string title = "GAME OVER";
  int title_width = title.length() * 6 * title_scale;
  TextRenderer::DrawText(sdl_renderer, (screen_width - title_width) / 2, screen_height / 6, title, title_scale, {255, 0, 0, 255});

  // YOUR SCORE
  int score_scale = 4;
  std::string score_text = "SCORE: " + std::to_string(score);
  int score_width = score_text.length() * 6 * score_scale;
  TextRenderer::DrawText(sdl_renderer, (screen_width - score_width) / 2, screen_height / 3, score_text, score_scale, {255, 255, 255, 255});

  // HIGH SCORES TITLE
  int list_start_y = screen_height / 2;
  TextRenderer::DrawText(sdl_renderer, center_x - (11 * 6 * 3) / 2, list_start_y, "HIGH SCORES", 3, {255, 255, 0, 255});

  // HIGH SCORES LIST
  int y_offset = list_start_y + 40;
  for (const auto& entry : high_scores) {
      int entry_width = entry.length() * 6 * 2;
      TextRenderer::DrawText(sdl_renderer, (screen_width - entry_width) / 2, y_offset, entry, 2, {200, 200, 200, 255});
      y_offset += 25;
  }

  // INSTRUCTIONS
  std::string restart_msg = "PRESS ENTER TO PLAY AGAIN";
  std::string quit_msg = "PRESS ESC TO QUIT";
  TextRenderer::DrawText(sdl_renderer, (screen_width - (restart_msg.length() * 6 * 2)) / 2, screen_height - 80, restart_msg, 2, {0, 255, 0, 255});
  TextRenderer::DrawText(sdl_renderer, (screen_width - (quit_msg.length() * 6 * 2)) / 2, screen_height - 50, quit_msg, 2, {255, 100, 100, 255});

  SDL_RenderPresent(sdl_renderer);
}
