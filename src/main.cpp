#include <iostream>
#include <string>
#include "controller.h"
#include "game.h"
#include "renderer.h"

int main() {
  constexpr std::size_t kFramesPerSecond{60};
  constexpr std::size_t kMsPerFrame{1000 / kFramesPerSecond};
  constexpr std::size_t kGridWidth{28};
  constexpr std::size_t kGridHeight{27};
  constexpr std::size_t kCellSize{24};
  constexpr std::size_t kScreenWidth{kGridWidth * kCellSize};
  constexpr std::size_t kScreenHeight{kGridHeight * kCellSize};

  Renderer renderer(kScreenWidth, kScreenHeight, kGridWidth, kGridHeight);
  Controller controller;

  bool play_again = true;
  bool quick_restart = false;
  std::string player_name = "";

  while (play_again) {
    // --- Start Screen Loop ---
    if (!quick_restart) player_name = "";
    bool start_game = quick_restart;
    bool quit = false;

    SDL_StartTextInput(); 
    while (!start_game && !quit) {
      controller.HandleInputName(quit, player_name, start_game);
      renderer.RenderStartScreen(player_name);
      SDL_Delay(16); // ~60 FPS for the menu
    }
    SDL_StopTextInput();

    if (quit) break;

    Game game(kGridWidth, kGridHeight);
    game.SetPlayerName(player_name);
    game.Run(controller, renderer, kMsPerFrame);

    if (game.RestartRequested()) {
      quick_restart = true;
      continue;
    }
    quick_restart = false;

    std::cout << "Game has terminated successfully!\n";
    
    // --- Game Over Screen Loop ---
    auto high_scores = game.GetHighScores();
    std::vector<std::string> high_score_strings;
    for (const auto& entry : high_scores) {
        high_score_strings.push_back(entry.name + " : " + std::to_string(entry.score));
    }

    bool game_over_screen = true;
    bool restart = false;
    
    while (game_over_screen && !quit) {
        controller.HandleInputGameOver(quit, restart);
        if (restart) {
            game_over_screen = false;
        } else if (quit) {
            play_again = false;
        }
        renderer.RenderGameOverScreen(game.GetScore(), high_score_strings);
        SDL_Delay(16);
    }
  }
  return 0;
}
