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

std::vector<KakuroSolver::BoardRestriction> KakuroSolver::KakuroSolverBoard::InitializeRestrictions() {
  std::vector<BoardRestriction> restrictions;

  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      if (board.GetTileType(row, col) == KakuroTileType::BLOCK && (board.GetHorizontalValue(row, col) != 0 || board.GetVerticalValue(row, col) != 0)) {
        if (board.GetHorizontalValue(row, col) != 0) {
          restrictions.push_back(FindRestriction(row, col, true));
        }
        if (board.GetVerticalValue(row, col) != 0) {
          restrictions.push_back(FindRestriction(row, col, false));
        }
      }
    }
  }
  return restrictions;
}

int KakuroSolver::KakuroSolverBoard::GetPossibilities(int row, int col) {
  return possibilities[row][col];
}

KakuroSolver::BoardRestriction KakuroSolver::KakuroSolverBoard::FindRestriction(int startRow, int startCol, bool isHorizontal) {
  const int width = board.GetWidth();
  const int height = board.GetHeight();
  int value = isHorizontal ? board.GetHorizontalValue(startRow, startCol) : board.GetVerticalValue(startRow, startCol);

  int startIter = (isHorizontal ? startCol : startRow) + 1;
  int endIter = isHorizontal ? width : height;


  for (int i = startIter; i < endIter; i++) {
    int row = isHorizontal ? startRow : i;
    int col = isHorizontal ? i : startCol;
    if (board.GetTileType(row, col) == KakuroTileType::BLOCK) {
      int length = i - startIter;
      std::vector<int> partitions = GeneratePartitions(length, value);
      std::cout << "partitions found for value " << value << ":";
      for (int partition : partitions) {
        std::cout << " " << partition;
      }
      std::cout << std::endl;

      return {
        .row = startRow,
        .col = startCol,
        .length = length,
        .value = value,
        .isHorizontal = isHorizontal,
        .partitions = GeneratePartitions(length, value),
      };
    }
  }
  int length = endIter - startIter;
  return {
    .row = startRow,
    .col = startCol,
    .length = length,
    .value = value,
    .isHorizontal = isHorizontal,
    .partitions = GeneratePartitions(length, value),
  };
}

void KakuroSolver::KakuroSolverBoard::RemovePossibilities(int row, int col, int bitmask) {
  if(!board.IsOnBoard(row, col)) {
    std::cerr << "Trying to remove possibilities " << bitmask << " from off-board tile, row:" << row << ", col:" << col << std::endl;
    return;
  }
  std::cout << "Removing possibilities " << bitmask << " from row " << row << " col " << col << std::endl;
  possibilities[row][col] &= ~bitmask;
}

std::vector<int> KakuroSolver::KakuroSolverBoard::GeneratePartitions(int length, int targetSum) {
  std::vector<int> result;

  // Iterate through all possible digit combinations using bits 1-9
  // Maximum mask is (1 << 10) - 2 = 1022 (all bits 1-9 set)
  const unsigned int MAX_MASK = (1 << 10) - 2;

  for (unsigned int mask = 2; mask <= MAX_MASK; mask += 2) {
    // Count how many bits are set (should equal length)
    // Shift right by 1 to count bits 1-9 as bits 0-8 for popcount
    if (std::popcount(static_cast<unsigned int>(mask)) != length) {
      continue;
    }

    // Calculate sum of digits in this mask
    int sum = 0;
    for (int digit = 1; digit <= 9; digit++) {
      if (mask & (1 << digit)) {
        sum += digit;
      }
    }

    if (sum == targetSum) {
      result.push_back(mask);
    }
  }

  return result;
}
