#include "game.h"
#include <iostream>

#include <fstream>  
#include <string>    
#include <algorithm>
#include <exception>
#include <iomanip>
#include <ctime>
#include <future>
#include <functional>

#include "SDL.h"
#include "maze.h"

Game::Game(std::size_t grid_width, std::size_t grid_height): 
  pacman(grid_width, grid_height),
  engine(dev()),
  random_w(0, static_cast<int>(grid_width - 1)),
  random_h(0, static_cast<int>(grid_height - 1)),
  thread_pool(4) {

  std::ifstream infile("highscore.txt");
  std::string line;
  if (infile.is_open()) {
    if (std::getline(infile, line)) {
      if (!line.empty()) {
          try {
            high_score = std::stoi(line);
          } catch (const std::exception &) {
            high_score = 0;
            std::cerr << "Invalid high score data in highscore.txt. Resetting to 0.\n";
          }
      }
    }
    infile.close();
  }

  // Create four ghosts with different initial positions
  ghosts.push_back(std::make_shared<Ghost>(grid_width, grid_height, 11, 13, GhostColor::kRed));
  ghosts.push_back(std::make_shared<Ghost>(grid_width, grid_height, 12, 13, GhostColor::kPink));
  ghosts.push_back(std::make_shared<Ghost>(grid_width, grid_height, 13, 13, GhostColor::kCyan));
  ghosts.push_back(std::make_shared<Ghost>(grid_width, grid_height, 14, 13, GhostColor::kOrange));

  // PlaceFood();
  // Place several food objects
  foods.push_back(SDL_Point{1, 1});
  foods.push_back(SDL_Point{26, 1});
  foods.push_back(SDL_Point{1, 25});
  foods.push_back(SDL_Point{26, 25});

  for (std::size_t y = 0; y < map.size(); ++y) {
    for (std::size_t x = 0; x < map[y].size(); ++x) {
      // Create a pellet wherever the map has a '3'.
      if (map[y][x] == Maze::kPellet) {
        pellets.push_back(SDL_Point{static_cast<int>(x), static_cast<int>(y)});
      }
    }
  }
}

void Game::SetPlayerName(std::string const &name) {
  player_name = name;
}

void Game::SaveScoreToFile() {
  std::time_t t = std::time(nullptr);
  std::tm tm = *std::localtime(&t);

  std::ofstream outfile("game_history.txt", std::ios::app);
  if (outfile.is_open()) {
    outfile << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << " " << player_name << " " << score << "\n";
    outfile.close();
  }
}

void Game::UpdateHighScore() {
  if (score > high_score) {
    high_score = score;
    std::ofstream outfile("highscore.txt");
    if (outfile.is_open()) {
      outfile << high_score;
      outfile.close();
    }
  }
}

std::vector<Game::ScoreEntry> Game::GetHighScores() {
  std::ifstream infile("game_history.txt");
  std::vector<ScoreEntry> scores;
  if (!infile.is_open()) {
    return scores;
  }
  std::string line;

  while (std::getline(infile, line)) {
    // Expected format: YYYY-MM-DD HH:MM:SS Name Score
    // Date/Time is 19 chars + 1 space = 20 chars offset for name
    if (line.length() < 22) continue; 

    size_t last_space = line.find_last_of(' ');
    if (last_space == std::string::npos || last_space <= 20) continue;

    std::string score_str = line.substr(last_space + 1);
    std::string name = line.substr(20, last_space - 20);

    try {
      int score_val = std::stoi(score_str);
      scores.push_back({score_val, name});
    } catch (...) {
      continue;
    }
  }
  infile.close();

  std::sort(scores.begin(), scores.end(), [](const ScoreEntry &a, const ScoreEntry &b) {
    return a.score > b.score;
  });

  if (scores.size() > 5) {
    scores.resize(5);
  }

  return scores;
}

void Game::DisplayScoreboard() {
  auto scores = GetHighScores();

  std::cout << "\n=== TOP 5 HIGH SCORES ===\n";
  for (size_t i = 0; i < std::min(scores.size(), size_t(5)); ++i) {
    std::cout << (i + 1) << ". " << scores[i].name << ": " << scores[i].score << "\n";
  }
  std::cout << "=========================\n";
}

void Game::Run(Controller const &controller, Renderer &renderer,
               std::size_t target_frame_duration) {
  Uint32 title_timestamp = SDL_GetTicks();
  Uint32 frame_start;
  Uint32 frame_end;
  Uint32 frame_duration;
  int frame_count = 0;
  bool running = true;
  bool restart = false;

  mode_timer = SDL_GetTicks();

  while (running) {
    frame_start = SDL_GetTicks();

    // Input, Update, Render - the main game loop.
    controller.HandleInput(running, pacman, paused, restart);
    if (restart) {
      restart_requested = true;
      running = false;
    }
    if (!paused) Update();
    if (!pacman.alive) running = false;
    renderer.Render(pacman, foods, ghosts, map, pellets, paused);

    frame_end = SDL_GetTicks();

    // Keep track of how long each loop through the input/update/render cycle
    // takes.
    frame_count++;
    frame_duration = frame_end - frame_start;

    // After every second, update the window title.
    if (frame_end - title_timestamp >= 1000) {
      renderer.UpdateWindowTitle(score, high_score, frame_count);
      frame_count = 0;
      title_timestamp = frame_end;
    }

    // If the time for this frame is too small (i.e. frame_duration is
    // smaller than the target ms_per_frame), delay the loop to
    // achieve the correct frame rate.
    if (frame_duration < target_frame_duration) {
      SDL_Delay(target_frame_duration - frame_duration);
    }
  }

  if (!restart_requested) {
    UpdateHighScore();
    SaveScoreToFile();
  }
}

void Game::Update() {
  if (!pacman.alive) return;

  // Added map for the wall collisions
  pacman.Update(map);

  // Deterministic ghost updates.
  float snake_x_val = pacman.x;
  float snake_y_val = pacman.y;
  Pacman::Direction snake_direction = pacman.direction;
  Uint32 frame_time = SDL_GetTicks();

  // Global Scatter/Chase Timer Logic
  // Scatter for 7 seconds (7000ms), Chase for 20 seconds (20000ms)
  Uint32 mode_duration = (global_ghost_mode == GlobalGhostMode::kScatter) ? 7000 : 20000;
  if (frame_time - mode_timer > mode_duration) {
      global_ghost_mode = (global_ghost_mode == GlobalGhostMode::kScatter) ? GlobalGhostMode::kChase : GlobalGhostMode::kScatter;
      mode_timer = frame_time;
      for (auto &ghost : ghosts) {
          ghost->ReverseDirection();
      }
  }

  // Find Blinky's position (Red Ghost) for Inky's logic
  float blinky_x = 0.0f;
  float blinky_y = 0.0f;
  for (const auto &ghost : ghosts) {
    if (ghost->color == GhostColor::kRed) {
      blinky_x = ghost->x;
      blinky_y = ghost->y;
      break;
    }
  }

  const GlobalGhostMode current_mode = global_ghost_mode;
  const int pellets_remaining = static_cast<int>(pellets.size());

  std::vector<std::future<void>> futures;
  for (const auto &ghost : ghosts) {
    auto completion = std::make_shared<std::promise<void>>();
    futures.emplace_back(completion->get_future());

    thread_pool.enqueue(
        [this, ghost, completion, snake_x_val, snake_y_val, snake_direction,
         blinky_x, blinky_y, frame_time, current_mode, pellets_remaining]() {
          try {
            ghost->Update(snake_x_val, snake_y_val, snake_direction, blinky_x,
                          blinky_y, map, frame_time, current_mode,
                          pellets_remaining);
            completion->set_value();
          } catch (...) {
            completion->set_exception(std::current_exception());
          }
        });
  }

  for (auto &f : futures) {
    f.get();
  }

  // To handle pellet collection
  int new_x = static_cast<int>(pacman.x);
  int new_y = static_cast<int>(pacman.y);

  // Use an iterator-based loop to safely remove elements
  for (auto it = pellets.begin(); it != pellets.end(); ) {
    if (it->x == new_x && it->y == new_y) {
      score++;
      it = pellets.erase(it); // Erase the pellet and update the iterator
    } else {
      ++it;
    }
  }

  // Check for food collision
  for (auto it = foods.begin(); it != foods.end(); ) {
    if (it->x == new_x && it->y == new_y) {
      score++; // Give more points for special food

      // Activate ghost-destroying mode
      for (auto &ghost : ghosts) {
          if (!ghost->IsEaten()) {
            ghost->can_be_destroyed = true;
            ghost->temp_duration = 0.0f;
            ghost->ReverseDirection();
          }
      }

      // Erase the eaten food item and update the iterator
      it = foods.erase(it);
    } else {
      ++it;
    }
  }

  for (const auto &ghost : ghosts) {
    int ghost_x = static_cast<int>(ghost->x);
    int ghost_y = static_cast<int>(ghost->y);

    // Check for collision between snake and ghost
    if (new_x == ghost_x && new_y == ghost_y) {
        if (ghost->IsEaten()) {
            continue;
        }

        if (ghost->can_be_destroyed) {
            score += 10;
            ghost->MarkEaten();
        } else {
            // If the snake collides with an indestructible ghost, the snake dies
            pacman.alive = false;
            break;
        }
    }
  }

  if (pellets.empty() && foods.empty()) {
    std::cout << "You Win!" << std::endl;
    pacman.alive = false; // End the game
  }

  UpdateHighScore();
}

int Game::GetScore() const { return score; }
int Game::GetSize() const { return pacman.size; }
