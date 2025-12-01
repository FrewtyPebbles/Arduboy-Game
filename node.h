#pragma once

#include <Arduboy2.h>
#include <ArduinoSTL.h>
#include <vector>

class Scene;

class Node {
public:
  Node(uint8_t id);
  uint8_t id;

  virtual void update(Scene *scene, Arduboy2 & arduboy, const Sprites & sprites);

  std::vector<Node *> get_children();

  Node * get_parent();

  void append_child(Node * child);
  
  void remove_child(Node * child);

private:
  Node * parent = nullptr;
  std::vector<Node *> children;
};