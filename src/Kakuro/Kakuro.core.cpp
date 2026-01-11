#include "kakuro.h"
#include <iostream>
#include "../utils/utils.h"


void Kakuro::PrintSetupMenu() {

  std::cout << "Setting up board, set the values and use c to confirm board to solve" << std::endl;


  utils::MoveCursor(0, 4 + 2 * board.GetHeight());

  board.PrintBoard(1, 2);

  utils::MoveCursor(0, 4 + 2 * board.GetHeight());

  std::cout << "Keybinds: " << std::endl;
  std::cout << "w - move up     \t\t v - set vertical value" << std::endl;
  std::cout << "s - move down   \t\t h - set horizontal value" << std::endl;
  std::cout << "a - move left   \t\t e - set even tile" << std::endl;
  std::cout << "d - move right  \t\t o - set odd tile" << std::endl;
  std::cout << "q - quit to menu" << std::endl;
  std::cout << "c - confirm board" << std::endl;

}

void Kakuro::PrintSelection(int x, int y, int xOffset, int yOffset) {
  board.PrintTile(x, y, xOffset, yOffset, true);
}

int Kakuro::SetUpBoard() {
  const int xOffset = 1, yOffset = 2;

  int keyInput, numInput;
  char confirm;

  bool statusMessageDisplay = false;

  int x = 0, y = 0;

  PrintSetupMenu();

  while (true) {
    PrintSelection(x, y, xOffset, yOffset);
    keyInput = utils::GetKey();

    // clear status message or input
    if (!statusMessageDisplay) {
      utils::MoveCursor(xOffset, 2 * board.GetHeight() + yOffset);
      utils::ClearLine();
    }
    else {
      statusMessageDisplay = false;
    }

    switch (keyInput) {
      case 'q':
      return 0;

      case 'c':
        utils::MoveCursor(0, y * board.GetHeight() + 1 );
        std::cout << "Confirm board? All non-set tiles will be set to blocks (Y/N) ";
        std::cin >> confirm;
        if (confirm == 'Y' || confirm == 'y') {
          return 1;
        }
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

        case 'e':
        board.SetTileType(x, y, KakuroTileType::EVEN);
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;

        case 'o':
        board.SetTileType(x, y, KakuroTileType::ODD);
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;

        case 'v':
        utils::MoveCursor(xOffset, 2 * board.GetHeight() + yOffset);
        std::cout << "Enter vertical value: ";
        numInput = utils::GetNumber(0, 55);
        utils::MoveCursor(xOffset, 2 * board.GetHeight() + yOffset);
        utils::ClearLine();

        if (numInput != INT_MIN) {
          board.SetVerticalValue(x, y, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
        board.PrintTile(x, y, xOffset, yOffset, true);
        break;

        case 'h':
        utils::MoveCursor(xOffset, 2 * board.GetHeight() + yOffset);
        std::cout << "Enter horizontal value: ";
        numInput = utils::GetNumber(0, 55);
        utils::MoveCursor(xOffset, 2 * board.GetHeight() + yOffset);
        utils::ClearLine();

        if (numInput != INT_MIN) {
          board.SetHorizontalValue(x, y, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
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
