#include "KakuroSolver.h"
#include <iostream>


KakuroSolver::KakuroSolver(KakuroBoard& board) : board(board), solverBoard(board) {

}


void KakuroSolver::Solve() {

  std::cout << "Solving Kakuro Board..." << std::endl;

}


void KakuroSolver::CheckSumPartitions() {

  for (KakuroSolver::RestrictionPosition& restriction : solverBoard.InitializeRestrictions()) {

    int value = board.GetValue(restriction.row, restriction.col);
    int length = restriction.length;
    if (auto it = sumPartitions.find({length, value}); it != sumPartitions.end()) {
        auto const& [key, mask] = *it;
        RemoveSumPartition(restriction, mask);
    }
  }
}

void KakuroSolver::RemoveSumPartition(const RestrictionPosition& restriction, int partition) {
  int row = restriction.row;
  int col = restriction.col;

  for (int i = 1; i < restriction.length; i++) {
    for (int j = 1; j < 10; j++) {
      // remove if not in partition, since only partition number are valid for this restriction
      if (!(partition & (1 << j))) {
        if (restriction.isHorizontal) {
          solverBoard.RemovePossibility(row, col + i, j);
        }
        else {
          solverBoard.RemovePossibility(row + i, col, j);
        }
      }
    }
  }
}
