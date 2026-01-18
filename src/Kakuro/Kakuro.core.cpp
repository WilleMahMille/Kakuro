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

void Kakuro::PrintSelection(int row, int col, int xOffset, int yOffset) {
  board.PrintTile(row, col, xOffset, yOffset, true);
}

int Kakuro::SetUpBoard() {
  int keyInput, numInput;
  char confirm;

  bool statusMessageDisplay = false;

  int row = 0, col = 0;

  PrintSetupMenu();

  while (true) {
    PrintSelection(row, col, xMenuOffset, yMenuOffset);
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
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, false);
        if (row != 0)
          row--;
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

      case 's':
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, false);
        if (row != board.GetHeight() - 1)
          row++;
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

      case 'a':
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, false);
        if (col != 0)
          col--;
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

      case 'd':
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, false);
        if (col != board.GetWidth() - 1)
            col++;
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

        case 'b':
          board.SetTileType(row, col, KakuroTileType::BLOCK);
          board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

        case 'n':
          board.SetTileType(row, col, KakuroTileType::NUMBER);
          board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

        case 'v':
        utils::MoveCursor(xMenuOffset, 2 * board.GetHeight() + yMenuOffset);
        std::cout << "Enter vertical value: ";
        numInput = utils::GetNumber(0, 55);
        utils::ClearScreen();
        PrintSetupMenu();

        if (numInput != INT_MIN) {
          board.SetVerticalValue(row, col, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

        case 'h':
        utils::MoveCursor(xMenuOffset, 2 * board.GetHeight() + yMenuOffset);
        std::cout << "Enter horizontal value: ";
        numInput = utils::GetNumber(0, 55);
        utils::ClearScreen();
        PrintSetupMenu();

        if (numInput != INT_MIN) {
          board.SetHorizontalValue(row, col, numInput);
        }
        else {
          std::cout << "Number too large or small, please enter a valid number";
          statusMessageDisplay = true;
        }
        board.PrintTile(row, col, xMenuOffset, yMenuOffset, true);
        break;

      default:
        break;
    }
  }
}

void Kakuro::LoadTestBoard() {
  // Row 0: all blocks
  for (int col = 0; col < 12; col++) {
    board.SetTileType(0, col, KakuroTileType::BLOCK);
  }
  board.SetVerticalValue(0, 3, 20);
  board.SetVerticalValue(0, 4, 8);
  board.SetVerticalValue(0, 5, 12);
  board.SetVerticalValue(0, 9, 4);
  board.SetVerticalValue(0, 10, 7);

  // Row 1
  board.SetTileType(1, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(1, 0, 9);
  board.SetTileType(1, 2, KakuroTileType::BLOCK);
  board.SetHorizontalValue(1, 2, 36);
  board.SetVerticalValue(1, 2, 23);
  board.SetTileType(1, 7, KakuroTileType::BLOCK);
  board.SetVerticalValue(1, 7, 11);
  board.SetTileType(1, 8, KakuroTileType::BLOCK);
  board.SetVerticalValue(1, 8, 8);
  board.SetTileType(1, 11, KakuroTileType::BLOCK);

  // Row 2
  board.SetTileType(2, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(2, 0, 30);
  board.SetTileType(2, 6, KakuroTileType::BLOCK);
  board.SetHorizontalValue(2, 6, 7);
  board.SetVerticalValue(2, 6, 11);
  board.SetTileType(2, 11, KakuroTileType::BLOCK);

  // Row 3
  board.SetTileType(3, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(3, 0, 11);
  board.SetTileType(3, 5, KakuroTileType::BLOCK);
  board.SetHorizontalValue(3, 5, 29);
  board.SetVerticalValue(3, 5, 9);
  board.SetTileType(3, 8, KakuroTileType::BLOCK);
  board.SetVerticalValue(3, 8, 35);
  board.SetTileType(3, 9, KakuroTileType::BLOCK);
  board.SetVerticalValue(3, 9, 29);

  // Row 4
  board.SetTileType(4, 0, KakuroTileType::BLOCK);
  board.SetVerticalValue(4, 0, 8);
  board.SetTileType(4, 1, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 1, 24);
  board.SetTileType(4, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 4, 14);
  board.SetVerticalValue(4, 4, 10);
  board.SetTileType(4, 7, KakuroTileType::BLOCK);
  board.SetHorizontalValue(4, 7, 3);
  board.SetVerticalValue(4, 7, 9);
  board.SetTileType(4, 11, KakuroTileType::BLOCK);

  // Row 5
  board.SetTileType(5, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(5, 0, 14);
  board.SetTileType(5, 3, KakuroTileType::BLOCK);
  board.SetHorizontalValue(5, 3, 15);
  board.SetVerticalValue(5, 3, 17);
  board.SetTileType(5, 6, KakuroTileType::BLOCK);
  board.SetHorizontalValue(5, 6, 16);
  board.SetVerticalValue(5, 6, 12);
  board.SetTileType(5, 10, KakuroTileType::BLOCK);
  board.SetTileType(5, 11, KakuroTileType::BLOCK);

  // Row 6
  board.SetTileType(6, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(6, 0, 45);
  board.SetTileType(6, 10, KakuroTileType::BLOCK);
  board.SetTileType(6, 11, KakuroTileType::BLOCK);

  // Row 7
  board.SetTileType(7, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(7, 0, 13);
  board.SetTileType(7, 3, KakuroTileType::BLOCK);
  board.SetHorizontalValue(7, 3, 10);
  board.SetVerticalValue(7, 3, 15);
  board.SetTileType(7, 6, KakuroTileType::BLOCK);
  board.SetVerticalValue(7, 6, 19);
  board.SetTileType(7, 7, KakuroTileType::BLOCK);
  board.SetVerticalValue(7, 7, 6);
  board.SetTileType(7, 10, KakuroTileType::BLOCK);
  board.SetTileType(7, 11, KakuroTileType::BLOCK);

  // Row 8
  board.SetTileType(8, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(8, 0, 12);
  board.SetTileType(8, 3, KakuroTileType::BLOCK);
  board.SetHorizontalValue(8, 3, 7);
  board.SetVerticalValue(8, 3, 6);
  board.SetTileType(8, 6, KakuroTileType::BLOCK);
  board.SetVerticalValue(8, 6, 6);
  board.SetTileType(8, 10, KakuroTileType::BLOCK);
  board.SetVerticalValue(8, 10, 6);

  // Row 9
  board.SetTileType(9, 0, KakuroTileType::BLOCK);
  board.SetTileType(9, 1, KakuroTileType::BLOCK);
  board.SetHorizontalValue(9, 1, 9);
  board.SetTileType(9, 2, KakuroTileType::BLOCK);
  board.SetHorizontalValue(9, 2, 12);
  board.SetVerticalValue(9, 2, 13);
  board.SetTileType(9, 5, KakuroTileType::BLOCK);
  board.SetHorizontalValue(9, 5, 13);
  board.SetTileType(9, 6, KakuroTileType::BLOCK);
  board.SetHorizontalValue(9, 6, 10);
  board.SetVerticalValue(9, 6, 10);

  // Row 10
  board.SetTileType(10, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(10, 0, 19);
  board.SetTileType(10, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(10, 4, 29);
  board.SetTileType(10, 9, KakuroTileType::BLOCK);

  // Row 11
  board.SetTileType(11, 0, KakuroTileType::BLOCK);
  board.SetHorizontalValue(11, 0, 5);
  board.SetTileType(11, 4, KakuroTileType::BLOCK);
  board.SetHorizontalValue(11, 4, 24);
  board.SetTileType(11, 9, KakuroTileType::BLOCK);
  board.SetTileType(11, 10, KakuroTileType::BLOCK);
  board.SetTileType(11, 11, KakuroTileType::BLOCK);
}

void Kakuro::Solve() {
  utils::ClearScreen();
  std::cout << "Solving..." << std::endl;

  KakuroSolver solver(board);
  solver.Solve();
  std::cout << "Solved!" << std::endl;

  std::cout << "Board:" << std::endl;

  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      std::cout << board.GetValue(row, col);
    }
    std::cout << std::endl;
  }
  std::cout << "Possibilities:" << std::endl;

  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      int possibilities = solver.GetPossibilities(row, col);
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
