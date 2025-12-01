#pragma once

#include "node2d.h"
#include "vector.h"
#include "bitmaps.h"

class Sprite2D : public Node2D {
public:
  Sprite2D(uint8_t id, SpriteSheet sprite_sheet, uint8_t frame_count, uint8_t initial_frame = 0);

  void update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) override;
  
  uint8_t frame = 0;
  uint8_t frame_count;
  SpriteSheet sprite_sheet;
};