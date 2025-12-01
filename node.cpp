#include "node.h"

#include <algorithm>

#include "scene.h"

Node::Node(uint8_t id) : id(id) {}


std::vector<Node *> Node::get_children() {
  return children;
}

void Node::append_child(Node * child) {
  child->parent = this;
  children.push_back(child);
}
  
void Node::remove_child(Node * child) {
  child->parent = nullptr;
  children.erase(std::remove_if(children.begin(), children.end(), [&child](const Node * candidate) {
    return candidate->id == child->id;
  }), children.end());
}

Node * Node::get_parent() {
  return parent;
}

void Node::update(Scene *scene, Arduboy2 & arduboy, const Sprites & sprites) {
  for (Node * child : get_children()) {
    child->update(scene, arduboy, sprites);
  }
}