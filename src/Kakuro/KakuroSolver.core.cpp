#include "KakuroSolver.h"
#include <iostream>
#include <bit>
#include <iomanip>


KakuroSolver::KakuroSolver(KakuroBoard& board) : board(board), solverBoard(board) {
  restrictions = solverBoard.InitializeRestrictions();
}


void KakuroSolver::SolveAll() {
  std::cout << "Solving Kakuro Board..." << std::endl;

  int iterCount = 0;
  bool updated = true;
  while (updated && iterCount < 100) {
    iterCount++;
    std::cout << "iter: " << iterCount << std::endl;

    updated = SolveStep();
  }

  std::cout << "Solving complete." << std::endl;
}

bool KakuroSolver::SolveStep() {
  bool updated = false;
  updated = EliminatePartitions();
  UpdatePossibilitiesFromPartitions();
  updated = EliminateIncompatibleDigits() || updated;
  updated = UpdateValues() || updated;
  updated = EliminatePossibilities() || updated;


  return updated;
}

bool KakuroSolver::UpdateValues() {
  // iterates through the board and checks if any tile only has a single possibility remaining.
  // If so, it sets it
  bool updated = false;

  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      // value already set
      if (board.GetValue(row, col) != 0) {
        continue;
      }
      int possibilities = solverBoard.GetPossibilities(row, col);
      if (std::has_single_bit(static_cast<unsigned int>(possibilities))) {
        int value = std::countr_zero(static_cast<unsigned int>(possibilities));
        board.SetValue(row, col, value);
        updated = true;
      }
    }
  }

  return updated;
}

bool KakuroSolver::EliminatePossibilities() {
  // Iterates through all restrictions and checks for any values set.
  // Removes all possibilities of those values from that restriction.

  for (BoardRestriction& restriction : restrictions) {
    int removeValues = 0;
    for (int i = 1; i <= restriction.length; i++) {
      int row = restriction.isHorizontal ? restriction.row : (restriction.row + i);
      int col = restriction.isHorizontal ? (restriction.col + i) : restriction.col;

      int value = board.GetValue(row, col);
      if (value != 0) {
        removeValues |= (1 << value);
      }
    }
    for (int i = 1; i <= restriction.length; i++) {
      int row = restriction.isHorizontal ? restriction.row : restriction.row + i;
      int col = restriction.isHorizontal ? restriction.col + i : restriction.col;

      if (board.GetValue(row, col) == 0) {
        solverBoard.RemovePossibilities(row, col, removeValues);
      }
    }

  }
  // unimplemented
  return false;
}

bool KakuroSolver::EliminatePartitions() {
  bool anyEliminated = false;

  for (BoardRestriction& restriction : restrictions) {
    std::vector<int> remainingPartitions;

    for (int partition : restriction.partitions) {
      if (IsPartitionValid(restriction, partition)) {
        remainingPartitions.push_back(partition);
      }
    }

    if (remainingPartitions.size() < restriction.partitions.size()) {
      if (remainingPartitions.size() == 0) {
        std::cerr << "Empty remaining partitions for restriction " << restriction.value << " at row " << restriction.row << " col " << restriction.col << ", solution wont be found" << std::endl;
      }

      anyEliminated = true;
      restriction.partitions = remainingPartitions;
    }
  }

  return anyEliminated;
}

bool KakuroSolver::IsPartitionValid(const BoardRestriction& restriction, int partition) {
  int includedPossibilities = 0;

  for (int cellIdx = 1; cellIdx <= restriction.length; cellIdx++) {
    int cellRow = restriction.isHorizontal ? restriction.row : restriction.row + cellIdx;
    int cellCol = restriction.isHorizontal ? restriction.col + cellIdx : restriction.col;

    int cellValue = board.GetValue(cellRow, cellCol);
    int cellPossibilities = solverBoard.GetPossibilities(cellRow, cellCol);

    includedPossibilities |= cellPossibilities;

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
  // All numbers in partition must be found atleast once
  if ((includedPossibilities & partition) != partition) {
    return false;
  }
  return true;
}

void KakuroSolver::UpdatePossibilitiesFromPartitions() {
  for (const BoardRestriction& restriction : restrictions) {
    int allowedDigits = ComputeAllowedDigits(restriction);
    if (allowedDigits == 0) {
      std::cerr << "Zero allowed digits for restriction at row " << restriction.row << " col " << restriction.col << " with value " << restriction.value << " and length " << restriction.length << std::endl;
    }
    RemoveDisallowedPossibilities(restriction, allowedDigits);
  }
}

bool KakuroSolver::EliminateIncompatibleDigits() {
  // Eliminates digits that do not have a compatible partition,
  // i.e. removes any digits that do not have compatible partitions.

  bool updated = false;

  for (const BoardRestriction& restriction: restrictions) {
    for (int cellIdx = 0; cellIdx < restriction.length; cellIdx++) {

      int cellRow = restriction.isHorizontal ? restriction.row : restriction.row + cellIdx;
      int cellCol = restriction.isHorizontal ? restriction.col + cellIdx : restriction.col;
      // check if value is already set
      if (board.GetValue(cellRow, cellCol) != 0) {
        continue;
      }
      int currentPossibilities = solverBoard.GetPossibilities(cellRow, cellCol);
      int consistentDigits = 0;

      for (int digit = 1; digit <= 9; digit++) {
        if (!(currentPossibilities & (1 << digit))) {
          continue;
        }
        if (CheckDigitCompatibility(restriction, digit, cellIdx)) {
          consistentDigits |= (1 << digit);
        }
      }
      // Remove inconsistent digits
      if (consistentDigits != currentPossibilities) {
        int toRemove = currentPossibilities & ~consistentDigits;
        solverBoard.RemovePossibilities(cellRow, cellCol, toRemove);
        updated = true;
      }
    }
  }
  return updated;
}

bool KakuroSolver::CheckDigitCompatibility(const BoardRestriction& restriction, int digit, int cellIdx) {
  // Checks if a digit has compatible partitions in other positions of a restriction,
  // i.e. ensures that a digit can be valid in a given position.

  // Stores all partitions that contain this digit
  std::vector<int> partitionsWithDigit;
  for (int partition : restriction.partitions) {
    if (partition & (1 << digit)) {
      partitionsWithDigit.push_back(partition);
    }
  }


  for (int otherIdx = 1; otherIdx <= restriction.length; otherIdx++) {
    if (otherIdx == cellIdx) continue;

    int otherRow = restriction.isHorizontal ? restriction.row : restriction.row + otherIdx;
    int otherCol = restriction.isHorizontal ? restriction.col + otherIdx : restriction.col;

    int otherValue = board.GetValue(otherRow, otherCol);
    if (otherValue != 0) {
      // Other cell has a value, ensure a partition with the provided digit and this value exists.
      bool foundCompatiblePartition = false;
      for (int partition : partitionsWithDigit) {
        if (partition & (1 << otherValue)) {
          foundCompatiblePartition = true;
          break;
        }
      }
      if (!foundCompatiblePartition) {
        return false;
      }
    } else {
      // Other cell doesn't have value, check if any compatible values exist.
      int compatibleValues = 0;
      for (int partition : partitionsWithDigit) {
        // Remove our candidate digit from partition (since current cell will use it)
        int remainingDigits = partition & ~(1 << digit);
        // Intersect with other cell's current possibilities
        compatibleValues |= (remainingDigits & solverBoard.GetPossibilities(otherRow, otherCol));
      }

      // If no compatible values found, this digit doesn't work
      if (compatibleValues == 0) {
        return false;
      }
    }
  }

  return true;
}

int KakuroSolver::ComputeAllowedDigits(const BoardRestriction& restriction) {
  int allowed = 0;
  for (int partition : restriction.partitions) {
    allowed |= partition;
  }
  return allowed;
}

void KakuroSolver::RemoveDisallowedPossibilities(const BoardRestriction& restriction, int allowedDigits) {
  const int ALL_DIGITS_MASK = (1 << 10) - 2;

  for (int i = 1; i <= restriction.length; i++) {
    int cellRow = restriction.isHorizontal ? restriction.row : restriction.row + i;
    int cellCol = restriction.isHorizontal ? restriction.col + i : restriction.col;

    int disallowedDigits = ALL_DIGITS_MASK & ~allowedDigits;


    solverBoard.RemovePossibilities(cellRow, cellCol, disallowedDigits);

  }
}

void KakuroSolver::PrintBoardWithPossibilities(bool includePartitions) {
  const int cellWidth = 7;  // Width for each cell
  const int cellHeight = 3; // Height for each cell (3 rows for 3x3 grid)

  std::cout << "Board with Possibilities:" << std::endl;

  for (int row = 0; row < board.GetHeight(); row++) {
    // Print top border of row
    for (int col = 0; col < board.GetWidth(); col++) {
      std::cout << "+";
      for (int i = 0; i < cellWidth; i++) {
        std::cout << "-";
      }
    }
    std::cout << "+" << std::endl;

    // Print each of the 3 lines for this row
    for (int lineInCell = 0; lineInCell < cellHeight; lineInCell++) {
      for (int col = 0; col < board.GetWidth(); col++) {
        std::cout << "|";

        KakuroTileType type = board.GetTileType(row, col);

        if (type == KakuroTileType::BLOCK) {
          // Print block tile with clue values
          if (lineInCell == 0) {
            int horizontal = board.GetHorizontalValue(row, col);
            if (horizontal > 0) {
              std::cout << "\\  " << std::setw(2) << horizontal << "  ";
            } else {
              std::cout << " \\     ";
            }
          } else if (lineInCell == 1) {
            std::cout << "   \\   ";
          } else {
            int vertical = board.GetVerticalValue(row, col);
            if (vertical > 0) {
              std::cout << "  " << std::setw(2) << vertical << "  \\";
            } else {
              std::cout << "     \\ ";
            }
          }
        } else {
          // NUMBER tile - print possibilities as 3x3 grid
          int possibilities = solverBoard.GetPossibilities(row, col);
          int cellValue = board.GetValue(row, col);

          if (cellValue != 0) {
            // Cell is solved - show the value centered
            if (lineInCell == 1) {
              std::cout << "  [" << cellValue << "]  ";
            } else {
              std::cout << "       ";
            }
          } else {
            // Show possibilities
            std::cout << " ";
            for (int digitInLine = 0; digitInLine < 3; digitInLine++) {
              int digit = lineInCell * 3 + digitInLine + 1;
              if (possibilities & (1 << digit)) {
                std::cout << digit;
              } else {
                std::cout << " ";
              }
              if (digitInLine < 2) std::cout << " ";
            }
            std::cout << " ";
          }
        }
      }
      std::cout << "|" << std::endl;
    }
  }

  // Print bottom border
  for (int col = 0; col < board.GetWidth(); col++) {
    std::cout << "+";
    for (int i = 0; i < cellWidth; i++) {
      std::cout << "-";
    }
  }
  std::cout << "+" << std::endl;

  int unsolvedCells = 0;
  for (int row = 0; row < board.GetHeight(); row++) {
    for (int col = 0; col < board.GetWidth(); col++) {
      if (board.GetTileType(row, col) == KakuroTileType::NUMBER && board.GetValue(row, col) == 0) {
        unsolvedCells++;
      }
    }
  }

  if (unsolvedCells != 0) {
    std::cout << "Could not solve all cells, # of unsolved cells: " << unsolvedCells << std::endl;
  }

  if(includePartitions) {
    for (BoardRestriction restriction : restrictions) {
      std::cout << "Restriction " << restriction.value << " at row " << restriction.row << " col " << restriction.col << " has partitions: ";
      for (int partition : restriction.partitions) {
        std::cout << "{ ";
        for (int digit = 1; digit < 10; digit++){
          if ((partition & (1 << digit)) != 0) {
            std::cout << digit << " ";
          }
        }
        std::cout << "} ";
      }
      std::cout << std::endl;
    }
  }

}
