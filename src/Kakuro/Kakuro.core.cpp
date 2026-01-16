#include "kakuro.h"
#include <iostream>
#include "../utils/utils.h"
#include "KakuroSolver.h"


void Kakuro::PrintSetupMenu() {
  utils::MoveCursor(0,0);

  std::cout << "Setting up board, set the values and use c to confirm board to solve" << std::endl;


  utils::MoveCursor(0, 4 + 2 * board.GetHeight());

  PrintBoard();

  utils::MoveCursor(0, 4 + 2 * board.GetHeight());

  std::cout << "Keybinds: " << std::endl;
  std::cout << "w - move up     \t\t v - set vertical value" << std::endl;
  std::cout << "s - move down   \t\t h - set horizontal value" << std::endl;
  std::cout << "a - move left   \t\t n - set number tile type" << std::endl;
  std::cout << "d - move right  \t\t b - set block tile type" << std::endl;
  std::cout << "q - quit to menu" << std::endl;
  std::cout << "c - confirm board" << std::endl;

}

void Kakuro::PrintSelection(int x, int y, int xOffset, int yOffset) {
  board.PrintTile(x, y, xOffset, yOffset, true);
}

int Kakuro::SetUpBoard() {


  int keyInput, numInput;
  char confirm;

  bool statusMessageDisplay = false;

  int x = 0, y = 0;

  PrintSetupMenu();

  while (true) {
    PrintSelection(x, y, xMenuOffset, yMenuOffset);
    keyInput = utils::GetKey();

    // clear status message or input
    if (!statusMessageDisplay) {
      utils::MoveCursor(xMenuOffset, 2 * board.GetHeight() + yMenuOffset);
      utils::ClearLine();
    }
    else {
      statusMessageDisplay = false;
    }

    switch (keyInput) {
      case 'q':
      return 0;

      case 'c':
        utils::MoveCursor(0, 2 * board.GetHeight() + yMenuOffset);
        std::cout << "Confirm board? All non-set tiles will be set to blocks (Y/N) ";
        std::cin >> confirm;
        if (confirm == 'Y' || confirm == 'y') {
          return 1;
        }
        utils::ClearScreen();
        PrintSetupMenu();
        break;

      case 'w':
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, false);
        if (y != 0)
          y--;
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

      case 's':
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, false);
        if (y != board.GetHeight() - 1)
          y++;
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

      case 'a':
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, false);
        if (x != 0)
          x--;
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

      case 'd':
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, false);
        if (x != board.GetWidth() - 1)
            x++;
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

        case 'b':
          board.SetTileType(x, y, KakuroTileType::BLOCK);
          board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

        case 'n':
          board.SetTileType(x, y, KakuroTileType::NUMBER);
          board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

        case 'v':
        utils::MoveCursor(xMenuOffset, 2 * board.GetHeight() + yMenuOffset);
        std::cout << "Enter vertical value: ";
        numInput = utils::GetNumber(0, 55);
        utils::ClearScreen();
        PrintSetupMenu();

        if (numInput != INT_MIN) {
          board.SetVerticalValue(x, y, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

        case 'h':
        utils::MoveCursor(xMenuOffset, 2 * board.GetHeight() + yMenuOffset);
        std::cout << "Enter horizontal value: ";
        numInput = utils::GetNumber(0, 55);
        utils::ClearScreen();
        PrintSetupMenu();

        if (numInput != INT_MIN) {
          board.SetHorizontalValue(x, y, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
        board.PrintTile(x, y, xMenuOffset, yMenuOffset, true);
        break;

      default:
        break;
    }
  }
}

void Kakuro::Solve() {
  utils::ClearScreen();
  std::cout << "Solving..." << std::endl;

  KakuroSolver solver(board);
  solver.Solve();
  std::cout << "Solved!" << std::endl;

  std::cout << "Board:" << std::endl;

  for (int j = 0; j < board.GetHeight(); j++) {
    for (int i = 0; i < board.GetWidth(); i++) {
      std::cout << board.GetValue(i, j);
    }
    std::cout << std::endl;
  }
  std::cout << "Possibilities:" << std::endl;

  for (int j = 0; j < board.GetHeight(); j++) {
    for (int i = 0; i < board.GetWidth(); i++) {
      int possibilities = solver.GetPossibilities(i, j);
      for (int k = 1; k < 10; k++) {
        if (possibilities & (1 << k)) {
          std::cout << k;
        }
      }
      std::cout << "|";
    }
    std::cout << std::endl;
  }
}
