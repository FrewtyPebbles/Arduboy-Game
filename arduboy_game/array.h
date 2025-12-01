#pragma once

#include <stdint.h>

template <typename T, uint8_t N> class Array {
public:
  Array(T default_value) {
      // Initialize elements if needed
      for (uint8_t i = 0; i < N; ++i) {
          data[i] = default_value; // Default-construct elements
      }
  }

  Array() {
      // Initialize elements if needed
      for (uint8_t i = 0; i < N; ++i) {
          data[i] = T(); // Default-construct elements
      }
  }

  T& operator[](uint8_t index) {
      if (index >= N) {
          // Handle out-of-bounds access, e.g., throw an exception
          Serial.println("Error: Attempted access with invalid index.");
      }
      return data[index];
  }


  const T& operator[](uint8_t index) const {
      if (index >= N) {
          Serial.println("Error: Attempted access with invalid index.");
      }
      return data[index];
  }

  // Member function to get the size of the array
  uint8_t size() const {
      return N;
  }

private:
  T data[N]; // Array of type T with a fixed size N
};