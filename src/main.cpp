#include "Kakuro/Kakuro.h"
#include "./utils/utils.h"


int main() {
  std::setlocale(LC_ALL, "");

  int setup = 0;
  Kakuro kakuro;

  while (setup == 0) {
    utils::ClearScreen();
    int width, height;
    utils::MoveCursor(0, 0);
    std::cout << "Enter width: ";
    std::cin >> width;
    std::cout << "Enter height: ";
    std::cin >> height;
    utils::ClearScreen();
    utils::MoveCursor(0, 0);

    Kakuro kakuro = Kakuro(width, height);
    setup = kakuro.SetUpBoard();
  }

  kakuro.Solve();


  return 0;
}
