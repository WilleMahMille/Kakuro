#include "KakuroSolver.h"
#include <iostream>

KakuroSolver::KakuroSolverBoard::KakuroSolverBoard(KakuroBoard& board) : board(board) {
  InitializePossibilities();
}


void KakuroSolver::KakuroSolverBoard::InitializePossibilities() {
  int width = board.GetWidth();
  int height = board.GetHeight();

  int value = 0;

  for (int i = 1; i < 10; i++) {
    value |= (1 << i);
  }

  possibilities = std::vector <std::vector<int > >(
    width,
    std::vector < int >(
      height, value
    )
  );

  // remove all possibilities for blocked tiles
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      if (board.GetTileType(i, j) == KakuroTileType::BLOCK) {
        possibilities[i][j] = 0;
      }
    }
  }
}

std::vector<KakuroSolver::RestrictionPosition> KakuroSolver::KakuroSolverBoard::InitializeRestrictions() {
  std::vector<RestrictionPosition> restrictions;

  for (int i = 0; i < board.GetWidth(); i++) {
    for (int j = 0; j < board.GetHeight(); j++) {
      if (board.GetTileType(i, j) == KakuroTileType::BLOCK && (board.GetHorizontalValue(i, j) != 0 || board.GetVerticalValue(i, j) != 0)) {
        if (board.GetHorizontalValue(i, j) != 0) {
          restrictions.push_back(FindHorizontalRestriction(i, j));
        }
        if (board.GetVerticalValue(i,j) != 0 ) {
          restrictions.push_back(FindVerticalRestriction(i, j));
        }
      }
    }
  }
  return restrictions;
}

int KakuroSolver::KakuroSolverBoard::GetPossibilities(int row, int col) {
  return possibilities[row][col];
}

KakuroSolver::RestrictionPosition KakuroSolver::KakuroSolverBoard::FindHorizontalRestriction(int row, int col) {
  const int width = board.GetWidth();

  for (int i = col + 1; i < width; i++) {
    if (board.GetTileType(row, i) == KakuroTileType::BLOCK) {
      KakuroSolver::RestrictionPosition restriction = {
        .row = row,
        .col = col,
        .length = i - (col + 1),
        .value = board.GetHorizontalValue(row, col),
        .isHorizontal = true,
      };
      return restriction;
    }
  }
  return {
    .row = row,
    .col = col,
    .length = width - (col + 1),
    .value = board.GetHorizontalValue(row, col),
    .isHorizontal = true,
  };
}

KakuroSolver::RestrictionPosition KakuroSolver::KakuroSolverBoard::FindVerticalRestriction(int row, int col) {
  const int height = board.GetHeight();

  for (int i = row + 1; i < height; i++) {
    if (board.GetTileType(i, col) == KakuroTileType::BLOCK) {
      return {
        .row = row,
        .col = col,
        .length = i - (row + 1),
        .value = board.GetVerticalValue(row, col),
        .isHorizontal = false,
      };
    }
  }
  return {
    .row = row,
    .col = col,
    .length = height - (row + 1),
    .value = board.GetVerticalValue(row, col),
    .isHorizontal = false,
  };
}


void KakuroSolver::KakuroSolverBoard::RemovePossibility(int row, int col, int value) {
  if(!board.IsOnBoard(row, col)) {
    std::cerr << "Trying to remove possibility " << value << " from off-board tile, row:" << row << ", col:" << col << std::endl;
    return;
  }
  if (!(value > 0 && value < 10)){
    std::cerr << "Trying to remove unsupported value (not in 1-9)" << std::endl;
    return;
  }
  std::cout << "Removing possibility " << value << " from row:" << row << " col:" << col << std::endl;
  possibilities[row][col] &= ~(1 << value);
}
