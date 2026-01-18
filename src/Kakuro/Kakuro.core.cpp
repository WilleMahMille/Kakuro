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
          board.SetColValue(row, col, numInput);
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
          board.SetRowValue(row, col, numInput);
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
  // Board is 10 columns x 12 rows based on the provided image

  // Row 0: all blocks with vertical clues
  for (int col = 0; col < 10; col++) {
    board.SetTileType(0, col, KakuroTileType::BLOCK);
  }
  board.SetColValue(0, 3, 29);
  board.SetColValue(0, 4, 11);
  board.SetColValue(0, 7, 30);
  board.SetColValue(0, 8, 10);
  board.SetColValue(0, 9, 4);

  // Row 1
  board.SetTileType(1, 0, KakuroTileType::BLOCK);
  board.SetTileType(1, 1, KakuroTileType::BLOCK);
  board.SetColValue(1, 1, 3);
  board.SetTileType(1, 2, KakuroTileType::BLOCK);
  board.SetColValue(1, 2, 30);
  board.SetRowValue(1, 2, 8);
  // cols 3-4: number cells
  board.SetTileType(1, 5, KakuroTileType::BLOCK);
  board.SetTileType(1, 6, KakuroTileType::BLOCK);
  board.SetColValue(1, 6, 7);
  board.SetRowValue(1, 6, 8);
  // cols 7-9: number cells


  // Row 2
  board.SetTileType(2, 0, KakuroTileType::BLOCK);
  board.SetRowValue(2, 0, 24);
  // cols 1-4: number cells
  board.SetTileType(2, 5, KakuroTileType::BLOCK);
  board.SetColValue(2, 5, 28);
  board.SetRowValue(2, 5, 25);
  // cols 6-9: number cells

  // Row 3
  board.SetTileType(3, 0, KakuroTileType::BLOCK);
  board.SetRowValue(3, 0, 30);
  // cols 1-8: number cells
  board.SetTileType(3, 8, KakuroTileType::BLOCK);
  board.SetColValue(3, 8, 42);
  board.SetTileType(3, 9, KakuroTileType::BLOCK);

  // Row 4
  board.SetTileType(4, 0, KakuroTileType::BLOCK);
  board.SetTileType(4, 1, KakuroTileType::BLOCK);
  board.SetColValue(4, 1, 20);
  board.SetRowValue(4, 1, 19);
  // cols 2-5: number cells
  board.SetTileType(4, 6, KakuroTileType::BLOCK);
  board.SetColValue(4, 6, 9);
  board.SetRowValue(4, 6, 4);
  // cols 7-9: number cells
  board.SetTileType(4, 9, KakuroTileType::BLOCK);
  board.SetColValue(4, 9, 11);

  // Row 5
  board.SetTileType(5, 0, KakuroTileType::BLOCK);
  board.SetRowValue(5, 0, 13);
  // cols 1-2: number cells
  board.SetTileType(5, 3, KakuroTileType::BLOCK);
  board.SetTileType(5, 4, KakuroTileType::BLOCK);
  board.SetRowValue(5, 4, 27);
  board.SetColValue(5, 4, 10);
  // cols 5-9: number cells

  // Row 6
  board.SetTileType(6, 0, KakuroTileType::BLOCK);
  board.SetRowValue(6, 0, 16);
  // cols 1-2: number cells
  board.SetTileType(6, 3, KakuroTileType::BLOCK);
  board.SetRowValue(6, 3, 12);
  board.SetColValue(6, 3, 32);
  // cols 4-6: number cells
  board.SetTileType(6, 7, KakuroTileType::BLOCK);
  board.SetRowValue(6, 7, 7);
  // col 8-9: number cell

  // Row 7
  board.SetTileType(7, 0, KakuroTileType::BLOCK);
  board.SetRowValue(7, 0, 20);
  // cols 1-5: number cells
  board.SetTileType(7, 6, KakuroTileType::BLOCK);
  board.SetColValue(7, 6, 21);
  board.SetTileType(7, 7, KakuroTileType::BLOCK);
  board.SetColValue(7, 7, 11);
  board.SetRowValue(7, 7, 5);
  // cols 8-9: number cells

  // Row 8
  board.SetTileType(8, 0, KakuroTileType::BLOCK);
  board.SetTileType(8, 1, KakuroTileType::BLOCK);
  board.SetRowValue(8, 1, 9);
  // cols 2-3: number cells
  board.SetTileType(8, 4, KakuroTileType::BLOCK);
  board.SetColValue(8, 4, 7);
  board.SetRowValue(8, 4, 12);
  // cols 5-8: number cells
  board.SetTileType(8, 9, KakuroTileType::BLOCK);
  board.SetColValue(8, 9, 11);

  // Row 9
  board.SetTileType(9, 0, KakuroTileType::BLOCK);
  board.SetTileType(9, 1, KakuroTileType::BLOCK);
  board.SetColValue(9, 1, 4);
  board.SetTileType(9, 2, KakuroTileType::BLOCK);
  board.SetColValue(9, 2, 10);
  board.SetRowValue(9, 2, 39);
  // cols 3-9: number cells

  // Row 10
  board.SetTileType(10, 0, KakuroTileType::BLOCK);
  board.SetRowValue(10, 0, 24);
  // cols 1-4: number cells
  board.SetTileType(10, 5, KakuroTileType::BLOCK);
  board.SetRowValue(10, 5, 13);
  // cols 6-9: number cells

  // Row 11
  board.SetTileType(11, 0, KakuroTileType::BLOCK);
  board.SetRowValue(11, 0, 11);
  // cols 1-3: number cells
  board.SetTileType(11, 4, KakuroTileType::BLOCK);
  board.SetTileType(11, 5, KakuroTileType::BLOCK);
  board.SetRowValue(11, 5, 14);
  // cols 6-7: number cells
  board.SetTileType(11, 8, KakuroTileType::BLOCK);
  board.SetTileType(11, 9, KakuroTileType::BLOCK);
}

void Kakuro::Solve() {
  utils::ClearScreen();
  std::cout << "Solving..." << std::endl;

  KakuroSolver solver(board);
  solver.Solve();
  std::cout << "Solved!" << std::endl;

  std::cout << "Board:" << std::endl;

  PrintBoard();

  std::cout << std::endl << std::endl;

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
