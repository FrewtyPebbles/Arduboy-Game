#pragma once

#include "node.h"
#include "vector.h"

class Transform2D;

class Node2D : public Node {
public:
  Node2D(uint8_t id);
  ~Node2D();

  Transform2D *transform;

  void update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) override;
};

class Transform2D {
public:
  Transform2D(Node * node);
  Transform2D(Node * node, Vec2I position, Vec2I scale, float rotation);

  Node * node;

  Vec2I position = Vec2I();
  Vec2I scale = Vec2I();
  float rotation = 0;

  Transform2D get_global_transform();

  void rotate(float angle_rad);
};