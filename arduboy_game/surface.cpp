#include <math.h>
#include <stdint.h>
#include "surface.h"
#include "utility.h"

SurfaceMaterial::SurfaceMaterial(FrameBuffer * frame_buffer, SpriteSheet * texel_palette, uint8_t texel_palette_size)
 : frame_buffer(frame_buffer), texel_palette(texel_palette), texel_palette_size(texel_palette_size) {}

Surface2D::Surface2D(uint8_t id, Node ** children, uint16_t children_count = 0, SurfaceMaterial * material, Vec2I dimensions, Vec2F origin)
 : Node2D(id, children, children_count), material(material), origin(origin){}

uint8_t SurfaceMaterial::get_texel_size() {
  if (texel_palette != nullptr)
    return texel_palette[0][0];
  return 0;
}


void Surface2D::update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) {
  Serial.println("SURFACE2D UPDATING");
  for (uint16_t data_index = 0; data_index < this->material->frame_buffer->data_size; ++data_index) {
    uint8_t data = this->material->frame_buffer->data[data_index];
    // Check if texel data index is within range
    if (data >= this->material->texel_palette_size) {
      Serial.print("Error: texel index value of ");
      Serial.print(data);
      Serial.print(" exceeds texel palette size of ");
      Serial.print(this->material->texel_palette_size);
      Serial.println("!");
      return;
    }


    Vec2I tex_pos = Vec2I(data_index % this->material->frame_buffer->dimensions.x, floor(data_index / this->material->frame_buffer->dimensions.x));
    
    SpriteSheet tex = this->material->texel_palette[data];

    // now scale to screen
    Vec2I start_of_scaled_texel = Vec2I(
      Utility::lerp(0, this->dimensions.x, static_cast<float>(tex_pos.x) / static_cast<float>(this->material->frame_buffer->dimensions.x)),
      Utility::lerp(0, this->dimensions.y, static_cast<float>(tex_pos.y) / static_cast<float>(this->material->frame_buffer->dimensions.y))
    );

    Vec2<uint16_t> texel_size = Vec2<uint16_t>(
      this->dimensions.x / this->material->frame_buffer->dimensions.x,
      this->dimensions.y / this->material->frame_buffer->dimensions.y
    ) / this->material->get_texel_size();

    // fill in the texel
    for (uint16_t x = 0; x < texel_size.x; ++x) {
      for (uint16_t y = 0; y < texel_size.y; ++y) {
        Vec2I scr_tex_pos = this->transform.get_global_transform().position - Vec2I(this->dimensions * this->origin) + tex_pos + Vec2I(x, y) * this->material->get_texel_size();
        sprites.drawOverwrite(scr_tex_pos.x, scr_tex_pos.y, tex, 0);
      }
    }
  }

  Node2D::update(scene, arduboy, sprites);
}