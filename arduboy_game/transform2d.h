#pragma once

#include "node.h"
#include "vector.h"

class Transform2D {
public:
  Transform2D(Node * node);
  Transform2D(Node * node, Vec2I position, Vec2I scale, float rotation);

  Node * node;

  Vec2I position = Vec2I(0, 0);
  Vec2F scale = Vec2I(1.0, 1.0);
  float rotation = 0;

  Transform2D get_global_transform();

  void rotate(float angle_rad);
};