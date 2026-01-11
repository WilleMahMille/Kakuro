#include <iostream>
#include <string>
#include "colors.h"

namespace utils {

  inline void MoveCursor(int x, int y) { std::cout << "\033[" << y << ";" << x << "H"; };
  inline void ClearLine() { std::cout << "\33[2K"; };
  inline void ClearScreen() { std::cout << "\33[2J"; };
  inline void SetColor(const char* color) { std::cout << color; };

  int GetKey();
  int GetNumber(int minValue = INT_MIN, int maxValue = INT_MAX);


}
