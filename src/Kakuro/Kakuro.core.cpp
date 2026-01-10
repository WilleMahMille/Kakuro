#include "kakuro.h"

#include <iostream>
#include "../utils/utils.h"


void Kakuro::PrintSetupMenu() {

  std::cout << "Setting up board, set the values and use c to confirm board to solve" << std::endl;

  board.PrintBoard(0, 2);


  utils::MoveCursor(0, 4 + 2 * board.GetHeight());

  std::cout << "Keybinds: ";
  std::cout << "w - move up" << std::endl;
  std::cout << "s - move down" << std::endl;
  std::cout << "a - move left" << std::endl;
  std::cout << "d - move right" << std::endl;
  std::cout << "v - set vertical value" << std::endl;
  std::cout << "h - set horizontal value" << std::endl;
  std::cout << "q - quit to menu" << std::endl;
  std::cout << "c - confirm board" << std::endl;

}

void Kakuro::PrintSelection(int x, int y, int xOffset, int yOffset) {
  board.PrintTile(x, y, xOffset, yOffset, true);
}

int Kakuro::SetUpBoard() {


  int keyInput, numInput;

  const int xOffset = 1, yOffset = 2;

  int x = 0, y = 0;
  char confirm;


  Kakuro::PrintSetupMenu();

  while (true) {
    PrintSelection(x, y, xOffset, yOffset);
    keyInput = utils::GetKey();

    switch (keyInput) {
      case 'q':
      return 0;
      case 'c':
        utils::MoveCursor(0, y * board.GetHeight() + 1 );
        std::cout << "Confirm board? (Y/N) ";
        std::cin >> confirm;
        if (confirm == 'Y' || confirm == 'y') {
          return 1;
        }
        utils::MoveCursor(0, y * board.GetHeight() + 1 );
        utils::ClearLine();
        break;
      case 'w':
        board.PrintTile(x, y, xOffset, yOffset, false);
        if (y != 0)
          y--;
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;
      case 's':
        board.PrintTile(x, y, xOffset, yOffset, false);
        if (y != board.GetHeight() - 1)
          y++;
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;
      case 'a':
        board.PrintTile(x, y, xOffset, yOffset, false);
        if (x != 0)
          x--;
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;
      case 'd':
        board.PrintTile(x, y, xOffset, yOffset, false);
        if (x != board.GetWidth() - 1)
            x++;
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;
        case 'v':
        utils::MoveCursor(0, 2 * board.GetHeight() + yOffset);
        std::cout << "Enter vertical value: ";
        numInput = utils::GetNumber();
        board.SetVerticalValue(x, y, numInput);

        utils::MoveCursor(0, 2 * board.GetHeight() + yOffset);
        utils::ClearLine();

        board.PrintTile(x, y, xOffset, yOffset, true);

        break;
        case 'h':
        utils::MoveCursor(0, 2 * board.GetHeight() + yOffset);
        std::cout << "Enter horizontal value: ";
        numInput = utils::GetNumber();
        board.SetHorizontalValue(x, y, numInput);

        utils::MoveCursor(0, 2 * board.GetHeight() + yOffset);
        utils::ClearLine();

        board.PrintTile(x, y, xOffset, yOffset, true);
        break;

      default:
        break;
    }
  }
}

void Kakuro::Solve() {
  std::cout << "Solving..." << std::endl;
}
