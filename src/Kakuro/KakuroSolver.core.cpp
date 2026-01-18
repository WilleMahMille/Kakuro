#include "KakuroSolver.h"
#include <iostream>
#include <bit>


KakuroSolver::KakuroSolver(KakuroBoard& board) : board(board), solverBoard(board) {
  restrictions = solverBoard.InitializeRestrictions();
  InitializePartitions();
}


void KakuroSolver::Solve() {
  std::cout << "Solving Kakuro Board..." << std::endl;

  int iterCount = 0;
  bool updated = true;
  while (updated && iterCount < 100) {
    iterCount++;
    std::cout << "iter: " << iterCount << std::endl;
    updated = EliminatePartitions();
    UpdatePossibilitiesFromPartitions();
    updated = UpdateValues() || updated;
  }

  std::cout << "Solving complete." << std::endl;
}

bool KakuroSolver::UpdateValues() {
  // iterates through the board and checks if any tile only has a single possibility remaining.
  // If so, it sets it and then updates the possibilities
  bool updated = false;
  std::vector<std::pair<int, int> > possibilityUpdates;

  for (int col = 0; col < board.GetWidth(); col++) {
    for (int row = 0; row < board.GetHeight(); row++) {
      if (board.GetValue(row, col) != 0) {
        continue;
      }
      int possibilities = solverBoard.GetPossibilities(row, col);
      if (std::has_single_bit(static_cast<unsigned int>(possibilities)) ) {
        int value = std::countr_zero(static_cast<unsigned int>(possibilities));
        std::cout << "setting value" << value << std::endl;
        board.SetValue(row, col, value);
        updated = true;
        possibilityUpdates.push_back({row, col});
      }
    }
  }


  // lastly update all possibilities. This is to allow for single forward steps,
  // without using information gained in the current step to calculate the current step.
  for (auto [row, col] : possibilityUpdates) {
    updated = UpdatePossibilities(row, col) || updated;
  }

  return updated;
}

bool KakuroSolver::UpdatePossibilities(int row, int col) {
  // unimplemented
  return false;
}

void KakuroSolver::InitializePartitions() {
  for (RestrictionPosition& restriction : restrictions) {
    restriction.partitions = GeneratePartitions(restriction.length, restriction.value);
  }
}

std::vector<int> KakuroSolver::GeneratePartitions(int length, int targetSum) {
  std::vector<int> result;

  // Iterate through all possible digit combinations (bitmasks from 1 to 511)
  // Each bit position 1-9 represents whether that digit is included
  for (int mask = 1; mask < (1 << 10); mask++) {
    // Check if this mask has the correct number of digits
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

bool KakuroSolver::EliminatePartitions() {
  bool anyEliminated = false;

  for (RestrictionPosition& restriction : restrictions) {
    std::vector<int> remainingPartitions;

    for (int partition : restriction.partitions) {
      if (IsPartitionValid(restriction, partition)) {
        remainingPartitions.push_back(partition);
      }
    }

    if (remainingPartitions.size() < restriction.partitions.size()) {
      anyEliminated = true;
      restriction.partitions = remainingPartitions;
    }
  }

  return anyEliminated;
}

bool KakuroSolver::IsPartitionValid(const RestrictionPosition& restriction, int partition) {
  for (int i = 1; i <= restriction.length; i++) {
    int cellRow = restriction.isHorizontal ? restriction.row : restriction.row + i;
    int cellCol = restriction.isHorizontal ? restriction.col + i : restriction.col;

    int cellValue = board.GetValue(cellRow, cellCol);
    int cellPossibilities = solverBoard.GetPossibilities(cellRow, cellCol);

    // If cell has a value, partition must include that digit
    if (cellValue != 0) {
      if (!(partition & (1 << cellValue))) {
        return false;
      }
    }
    // If cell has no value, partition must share at least one digit with possibilities
    else if ((partition & cellPossibilities) == 0) {
      return false;
    }
  }
  return true;
}

void KakuroSolver::UpdatePossibilitiesFromPartitions() {
  for (const RestrictionPosition& restriction : restrictions) {
    int allowedDigits = ComputeAllowedDigits(restriction);
    RemoveDisallowedPossibilities(restriction, allowedDigits);
  }
}

int KakuroSolver::ComputeAllowedDigits(const RestrictionPosition& restriction) {
  int allowed = 0;
  for (int partition : restriction.partitions) {
    allowed |= partition;
  }
  return allowed;
}

void KakuroSolver::RemoveDisallowedPossibilities(const RestrictionPosition& restriction, int allowedDigits) {
  for (int i = 1; i <= restriction.length; i++) {
    int cellRow = restriction.isHorizontal ? restriction.row : restriction.row + i;
    int cellCol = restriction.isHorizontal ? restriction.col + i : restriction.col;

    solverBoard.RemovePossibilities(cellRow, cellCol, ~allowedDigits);

  }
}
