#include "sprite2d.h"

#include "scene.h"

Sprite2D::Sprite2D(uint8_t id, SpriteSheet sprite_sheet, uint8_t frame_count, uint8_t initial_frame)
 : Node2D(id), sprite_sheet(sprite_sheet), frame_count(frame_count), frame(initial_frame) {}


void Sprite2D::update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) {
  Transform2D global_transform = this->transform->get_global_transform();
  sprites.drawOverwrite(global_transform.position.x, global_transform.position.y, sprite_sheet, frame);
  frame += 1;
  if (frame >= frame_count) {
    frame = 0;
  }
  
  Node2D::update(scene, arduboy, sprites); // update children next
}