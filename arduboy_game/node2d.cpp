#include "node2d.h"
#include "scene.h"

Node2D::Node2D(uint8_t id) : Node(id) {
  transform = new Transform2D(this);
}

Node2D::~Node2D() {
  delete transform;
}


Transform2D::Transform2D(Node * node)
  : node(node) {}
Transform2D::Transform2D(Node * node, Vec2I position, Vec2I scale, float rotation)
  : node(node), position(position), scale(scale), rotation(rotation) {}

Transform2D Transform2D::get_global_transform() {
  Node2D * parent;
  Vec2I global_position = position;
  Vec2I global_scale = scale;
  float global_rotation = rotation;
  while (parent = (Node2D *)node->get_parent()) {
    global_scale *= parent->transform->scale;
    global_rotation += parent->transform->rotation;
    //position
    Vec2I scaled_offset = global_position * parent->transform->scale;

    Vec2I rotated_offset = scaled_offset.rotate(parent->transform->rotation);
    
    global_position = parent->transform->position + rotated_offset;
  }
  return Transform2D(this->node, global_position, global_scale, global_rotation);
}

void Transform2D::rotate(float angle_rad) {
  this->rotation += angle_rad;
}

void Node2D::update(Scene * scene, Arduboy2 & arduboy, const Sprites & sprites) {
  arduboy.setCursor(transform->position.x, transform->position.y);
  
  Node::update(scene, arduboy, sprites); // update children next
}