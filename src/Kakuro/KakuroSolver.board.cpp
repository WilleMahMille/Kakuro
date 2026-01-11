#include "KakuroSolver.h"

KakuroSolver::KakuroSolverBoard::KakuroSolverBoard(KakuroBoard& board) : board(board) {
  InitializePossibilities();
}


void KakuroSolver::KakuroSolverBoard::InitializePossibilities() {
  int width = board.GetWidth();
  int height = board.GetHeight();

  possibilities = std::vector <std::vector<std::vector<bool> > >(
    width,
    std::vector < std::vector <bool> >(
      height, std::vector <bool> (10, false)
    )
  );

  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      AddPossibilities(i, j);
    }
  }
}

void KakuroSolver::KakuroSolverBoard::AddPossibilities(int row, int col) {
  KakuroTileType tileType = board.GetTileType(row, col);

  if (tileType == KakuroTileType::EVEN) {
    for (int i = 2; i < 10; i+=2) {
      possibilities[row][col][i] = true;
    }
  }
  if (tileType == KakuroTileType::ODD) {
    for (int i = 1; i < 10; i+=2) {
      possibilities[row][col][i] = true;
    }
  }
}
