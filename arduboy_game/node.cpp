#include "node.h"

#include "scene.h"


Node::Node(uint8_t id) : id(id) {}


Array<Node *, 10> Node::get_children() {
  return children;
}

bool Node::insert_child(Node * child) {
  for (size_t i = 0; i < children.size(); ++i) {
    if (children[i] == nullptr) {
      child->parent = this;
      children[i] = child;
      return true;
    }
  }
  return false;
}
  
bool Node::remove_child(Node * child) {
  for (size_t i = 0; i < children.size(); ++i) {
    if (children[i] == nullptr) {
      child->parent = nullptr;
      children[i] = nullptr;
      return true;
    }
  }
  return false;
}

Node * Node::get_parent() {
  return parent;
}

void Node::update(Scene *scene, Arduboy2 & arduboy, const Sprites & sprites) {
  for (size_t i = 0; i < children.size(); ++i) {
    if (children[i] != nullptr)
      children[i]->update(scene, arduboy, sprites);
  }
}