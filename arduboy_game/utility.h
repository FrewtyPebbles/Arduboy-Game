#pragma once

extern int __heap_start, *__brkval;

namespace Utility {
  template <typename T, typename FloatType>
  T lerp(T a, T b, FloatType t) {
      // Basic calculation: a + t * (b - a)
      return static_cast<T>(a + t * (b - a));
  }

  int freeRam();
};