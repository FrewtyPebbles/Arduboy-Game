#include "transform2d.h"
#include "node2d.h"

Transform2D::Transform2D(Node * node)
  : node(node) {}
Transform2D::Transform2D(Node * node, Vec2I position, Vec2I scale, float rotation)
  : node(node), position(position), scale(scale), rotation(rotation) {}

Transform2D Transform2D::get_global_transform() {
  Node2D * parent = this->node;
  Vec2I global_position = position;
  Vec2I global_scale = scale;
  float global_rotation = rotation;
  Serial.println("WHILE START");
  while ((parent = (Node2D *)parent->get_parent()) != nullptr) {
    Serial.println("TEST1");
    global_scale *= parent->transform.scale;
    Serial.println("TEST2");
    global_rotation += parent->transform.rotation;
    Serial.println("TEST3");
    //position
    Vec2I scaled_offset = global_position * parent->transform.scale;
    Serial.println("TEST4");
    Vec2I rotated_offset = scaled_offset.rotate(parent->transform.rotation);
    Serial.println("TEST5");
    global_position = parent->transform.position + rotated_offset;
    Serial.println("TEST6");
  }
  return Transform2D(this->node, global_position, global_scale, global_rotation);
}

void Transform2D::rotate(float angle_rad) {
  this->rotation += angle_rad;
}