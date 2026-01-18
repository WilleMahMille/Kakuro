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

void Kakuro::LoadTestBoard() {
  // Row 0: all blocks
  for (int x = 0; x < 12; x++) {
    board.SetTileType(x, 0, KakuroTileType::BLOCK);
  }
  board.SetVerticalValue(3, 0, 20);
  board.SetVerticalValue(4, 0, 8);
  board.SetVerticalValue(5, 0, 12);
  board.SetVerticalValue(9, 0, 4);
  board.SetVerticalValue(10, 0, 7);

  // Row 1
  board.SetTileType(0, 1, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 1, 9);
  board.SetTileType(2, 1, KakuroTileType::BLOCK);
  board.SetHorizontalValue(2, 1, 36);
  board.SetVerticalValue(2, 1, 23);
  board.SetTileType(7, 1, KakuroTileType::BLOCK);
  board.SetVerticalValue(7, 1, 11);
  board.SetTileType(8, 1, KakuroTileType::BLOCK);
  board.SetVerticalValue(8, 1, 8);
  board.SetTileType(11, 1, KakuroTileType::BLOCK);

  // Row 2
  board.SetTileType(0, 2, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 2, 30);
  board.SetTileType(6, 2, KakuroTileType::BLOCK);
  board.SetHorizontalValue(6, 2, 7);
  board.SetVerticalValue(6, 2, 11);
  board.SetTileType(11, 2, KakuroTileType::BLOCK);

  // Row 3
  board.SetTileType(0, 3, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 3, 11);
  board.SetTileType(5, 3, KakuroTileType::BLOCK);
  board.SetHorizontalValue(5, 3, 29);
  board.SetVerticalValue(5, 3, 9);
  board.SetTileType(8, 3, KakuroTileType::BLOCK);
  board.SetVerticalValue(8, 3, 35);
  board.SetTileType(9, 3, KakuroTileType::BLOCK);
  board.SetVerticalValue(9, 3, 29);

  // Row 4
  board.SetTileType(0, 4, KakuroTileType::BLOCK);
  board.SetVerticalValue(0, 4, 8);
  board.SetTileType(1, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(1, 4, 24);
  board.SetTileType(4, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 4, 14);
  board.SetVerticalValue(4, 4, 10);
  board.SetTileType(7, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(7, 4, 3);
  board.SetVerticalValue(7, 4, 9);
  board.SetTileType(11, 4, KakuroTileType::BLOCK);

  // Row 5
  board.SetTileType(0, 5, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 5, 14);
  board.SetTileType(3, 5, KakuroTileType::BLOCK);
  board.SetHorizontalValue(3, 5, 15);
  board.SetVerticalValue(3, 5, 17);
  board.SetTileType(6, 5, KakuroTileType::BLOCK);
  board.SetHorizontalValue(6, 5, 16);
  board.SetVerticalValue(6, 5, 12);
  board.SetTileType(10, 5, KakuroTileType::BLOCK);
  board.SetTileType(11, 5, KakuroTileType::BLOCK);

  // Row 6
  board.SetTileType(0, 6, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 6, 45);
  board.SetTileType(10, 6, KakuroTileType::BLOCK);
  board.SetTileType(11, 6, KakuroTileType::BLOCK);

  // Row 7
  board.SetTileType(0, 7, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 7, 13);
  board.SetTileType(3, 7, KakuroTileType::BLOCK);
  board.SetHorizontalValue(3, 7, 10);
  board.SetVerticalValue(3, 7, 15);
  board.SetTileType(6, 7, KakuroTileType::BLOCK);
  board.SetVerticalValue(6, 7, 19);
  board.SetTileType(7, 7, KakuroTileType::BLOCK);
  board.SetVerticalValue(7, 7, 6);
  board.SetTileType(10, 7, KakuroTileType::BLOCK);
  board.SetTileType(11, 7, KakuroTileType::BLOCK);

  // Row 8
  board.SetTileType(0, 8, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 8, 12);
  board.SetTileType(3, 8, KakuroTileType::BLOCK);
  board.SetHorizontalValue(3, 8, 7);
  board.SetVerticalValue(3, 8, 6);
  board.SetTileType(6, 8, KakuroTileType::BLOCK);
  board.SetVerticalValue(6, 8, 6);
  board.SetTileType(10, 8, KakuroTileType::BLOCK);
  board.SetVerticalValue(10, 8, 6);

  // Row 9
  board.SetTileType(0, 9, KakuroTileType::BLOCK);
  board.SetTileType(1, 9, KakuroTileType::BLOCK);
  board.SetHorizontalValue(1, 9, 9);
  board.SetTileType(2, 9, KakuroTileType::BLOCK);
  board.SetHorizontalValue(2, 9, 12);
  board.SetVerticalValue(2, 9, 13);
  board.SetTileType(5, 9, KakuroTileType::BLOCK);
  board.SetHorizontalValue(5, 9, 13);
  board.SetTileType(6, 9, KakuroTileType::BLOCK);
  board.SetHorizontalValue(6, 9, 10);
  board.SetVerticalValue(6, 9, 10);

  // Row 10
  board.SetTileType(0, 10, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 10, 19);
  board.SetTileType(4, 10, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 10, 29);
  board.SetTileType(9, 10, KakuroTileType::BLOCK);

  // Row 11
  board.SetTileType(0, 11, KakuroTileType::BLOCK);
  board.SetHorizontalValue(0, 11, 5);
  board.SetTileType(4, 11, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 11, 24);
  board.SetTileType(9, 11, KakuroTileType::BLOCK);
  board.SetTileType(10, 11, KakuroTileType::BLOCK);
  board.SetTileType(11, 11, KakuroTileType::BLOCK);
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
