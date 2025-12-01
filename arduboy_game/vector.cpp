#include "vector.h"

Vec2I::Vec2I(int x, int y) : x(x), y(y) {}

Vec2I::Vec2I(const Vec2I & other) : x(other.x), y(other.y) {}

Vec2I Vec2I::operator*(const Vec2I& other) const {
  return Vec2I(this->x * other.x, this->y * other.y);
}

Vec2I Vec2I::operator/(const Vec2I& other) const {
  return Vec2I(this->x / other.x, this->y / other.y);
}

Vec2I Vec2I::operator+(const Vec2I& other) const {
  return Vec2I(this->x + other.x, this->y + other.y);
}

Vec2I Vec2I::operator-(const Vec2I& other) const {
  return Vec2I(this->x - other.x, this->y - other.y);
}

void Vec2I::operator*=(const Vec2I& other) {
  auto res = *this * other;
  x = res.x;
  y = res.y;
}

void Vec2I::operator/=(const Vec2I& other) {
  auto res = *this / other;
  x = res.x;
  y = res.y;
}

void Vec2I::operator+=(const Vec2I& other) {
  auto res = *this + other;
  x = res.x;
  y = res.y;
}

void Vec2I::operator-=(const Vec2I& other) {
  auto res = *this - other;
  x = res.x;
  y = res.y;
}

int Vec2I::dot(const Vec2I& other) {
  return this->x * other.x + this->y * other.y;
}

int Vec2I::det(const Vec2I& other) {
  return this->x * other.y - this->y * other.x;
}

float Vec2I::angle_between(const Vec2I& other) {
  return atan2(this->det(other), this->dot(other));
}

float Vec2I::magnitude() {
  return sqrtf(static_cast<float>(this->dot(*this)));
}

Vec2I Vec2I::rotate(const float & angle_radians) {
  float old_x = x;
  float old_y = y;
  
  // Calculate Sine and Cosine of the angle once for efficiency
  float cos_theta = cos(angle_radians);
  float sin_theta = sin(angle_radians);

  // Apply the rotation formula
  return Vec2I(old_x * cos_theta - old_y * sin_theta, old_x * sin_theta + old_y * cos_theta);
}