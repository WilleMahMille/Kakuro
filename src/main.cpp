#include "Kakuro/Kakuro.h"
#include "./utils/utils.h"


int main() {
  std::setlocale(LC_ALL, "");

  int setup = 0;
  Kakuro *kakuro = nullptr;

  utils::ClearScreen();
  utils::MoveCursor(0, 0);
  std::cout << "1. New board" << std::endl;
  std::cout << "2. Load test board" << std::endl;
  std::cout << "Choice: ";

  int choice;
  std::cin >> choice;

  if (choice == 2) {
    kakuro = new Kakuro(10, 12);
    kakuro->LoadTestBoard();
    setup = 1;
  } else {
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

      kakuro = new Kakuro(width, height);
      setup = kakuro->SetUpBoard();
    }
  }

  utils::ClearScreen();


  kakuro->Solve();



  delete kakuro;

  return 0;
}
