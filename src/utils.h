#include <iostream>

namespace utils {

  inline void MoveCursor(int x, int y) { std::cout << "\033[" << y << ";" << x << "H"; };


}
