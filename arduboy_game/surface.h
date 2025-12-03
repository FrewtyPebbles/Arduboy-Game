#include <stdint.h>
#pragma once
// This is a surface on which shades can be rendered onto it from the bitmaps.h file
#include "node2d.h"
#include "frame_buffer.h"
#include "bitmaps.h"


// this is the base class that holds the render data and abstract functionality.
class SurfaceMaterial {
public:
  SurfaceMaterial(FrameBuffer * frame_buffer = nullptr, SpriteSheet * texel_palette = nullptr, uint8_t texel_palette_size = 0);

  //frame_buffer holds and computes the actual image.
  FrameBuffer * frame_buffer = nullptr;
  
  //texel_palette holds the different texel pallette values to choose from.
  //The index of each texel is its id. The frame buffer will hold a matrix of ids which will then be rendered to the raster surface, replacing each id with a texel.
  SpriteSheet * texel_palette = nullptr;

  // texel_palette_size is the number of textures in the palette.
  uint8_t texel_palette_size = 0;

  //the width and height of every texel are the same.
  uint8_t get_texel_size();
  
};

// This is the class that can be placed into the scene.
class Surface2D : public Node2D {
public:
  Surface2D(uint8_t id, Node ** children = nullptr, uint16_t children_count = 0, SurfaceMaterial * material = nullptr, Vec2I dimensions = Vec2I(0, 0), Vec2F origin = Vec2F(0.5, 0.5));
  
  Vec2F origin;
  
  Vec2I dimensions;

  SurfaceMaterial * material;

  void update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) override;

};
