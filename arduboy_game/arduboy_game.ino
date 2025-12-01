#include <Arduboy2.h>
#include <Sprites.h>

#include "bitmaps.h"
#include "scene.h"
#include "node2d.h"
#include "sprite2d.h"
#include "vector.h"

Arduboy2 arduboy;
Sprites sprites;
Scene main_scene = Scene();
Node2D root_node = Node2D(0);
Sprite2D cursor = Sprite2D(1, BitMaps::cursor, 1, 0);

void setup() {
  // put your setup code here, to run once:
  arduboy.begin();
  arduboy.setFrameRate(15);
  main_scene.root_node = &root_node;
  main_scene.root_node->insert_child(&cursor);
}

void loop() {
  if (!(arduboy.nextFrame()))
    return;

  arduboy.clear();

  update();
  main_scene.render(arduboy, sprites);

  arduboy.display();
}

void update() {
  Vec2I vel = Vec2I(0,0);
  if (arduboy.pressed(UP_BUTTON)) {
    vel.y += 1;
  }
  if (arduboy.pressed(DOWN_BUTTON)) {
    vel.y -= 1;
  }
  if (arduboy.pressed(LEFT_BUTTON)) {
    vel.x -= 1;
  }
  if (arduboy.pressed(RIGHT_BUTTON)) {
    vel.x += 1;
  }
  cursor.transform->position += vel;
}
