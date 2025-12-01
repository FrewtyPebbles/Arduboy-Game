#pragma once

#include <Arduboy2.h>

#include "array.h"


class Scene;

class Node {
public:
  Node(uint8_t id);
  uint8_t id;

  virtual void update(Scene *scene, Arduboy2 & arduboy, const Sprites & sprites);

  Array<Node *, 10> get_children();

  Node * get_parent();

  bool insert_child(Node * child);
  
  bool remove_child(Node * child);

private:
  Array<Node *, 10> children;
  Node * parent;
};