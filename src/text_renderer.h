#ifndef TEXT_RENDERER_H
#define TEXT_RENDERER_H

#include <string>
#include <vector>
#include "SDL.h"

class TextRenderer {
 public:
  static void DrawText(SDL_Renderer* renderer, int x, int y, const std::string& text, int scale, SDL_Color color);
};

#endif