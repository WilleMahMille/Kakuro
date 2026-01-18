#include "KakuroSolver.h"
#include <iostream>

KakuroSolver::KakuroSolverBoard::KakuroSolverBoard(KakuroBoard& board) : board(board) {
  InitializePossibilities();
}


void KakuroSolver::KakuroSolverBoard::InitializePossibilities() {
  int width = board.GetWidth();
  int height = board.GetHeight();

  int allDigits = 0;
  for (int i = 1; i < 10; i++) {
    allDigits |= (1 << i);
  }

  // Create possibilities indexed as [row][col]
  possibilities = std::vector<std::vector<int>>(
    height,
    std::vector<int>(width, allDigits)
  );

  // Remove all possibilities for blocked tiles
  for (int row = 0; row < height; row++) {
    for (int col = 0; col < width; col++) {
      if (board.GetTileType(row, col) == KakuroTileType::BLOCK) {
        possibilities[row][col] = 0;
      }
    }
  }
}

std::vector<KakuroSolver::RestrictionPosition> KakuroSolver::KakuroSolverBoard::InitializeRestrictions() {
  std::vector<RestrictionPosition> restrictions;

  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      if (board.GetTileType(row, col) == KakuroTileType::BLOCK && (board.GetHorizontalValue(row, col) != 0 || board.GetVerticalValue(row, col) != 0)) {
        if (board.GetHorizontalValue(row, col) != 0) {
          restrictions.push_back(FindHorizontalRestriction(row, col));
        }
        if (board.GetVerticalValue(row, col) != 0) {
          restrictions.push_back(FindVerticalRestriction(row, col));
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


void KakuroSolver::KakuroSolverBoard::RemovePossibilities(int row, int col, int bitmask) {
  if(!board.IsOnBoard(row, col)) {
    std::cerr << "Trying to remove possibilities " << bitmask << " from off-board tile, row:" << row << ", col:" << col << std::endl;
    return;
  }
  possibilities[row][col] &= ~bitmask;
}
