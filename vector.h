#pragma once

#include <math.h>

struct Vec2I {
  Vec2I(int x = 0, int y = 0);
  Vec2I(const Vec2I & other);

  int x;
  int y;

  Vec2I operator*(const Vec2I& other) const;

  Vec2I operator/(const Vec2I& other) const;
  
  Vec2I operator+(const Vec2I& other) const;

  Vec2I operator-(const Vec2I& other) const;

  void operator*=(const Vec2I& other);

  void operator/=(const Vec2I& other);
  
  void operator+=(const Vec2I& other);

  void operator-=(const Vec2I& other);

  int dot(const Vec2I& other);

  int det(const Vec2I& other);

  float angle_between(const Vec2I& other);

  float magnitude();

  Vec2I rotate(const float & angle_radians);

};