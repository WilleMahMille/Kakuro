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

KakuroSolver::RestrictionPosition KakuroSolver::KakuroSolverBoard::FindHorizontalRestriction(int row, int col) {
  const int width = board.GetWidth();

  for (int i = col; i < width; i++) {
    if (board.GetTileType(row, i) == KakuroTileType::BLOCK) {
      return {
        row,
        col,
        i - col,
        true,
      };
    }
  }
  return {
    row,
    col,
    width - col,
    true,
  };
}

KakuroSolver::RestrictionPosition KakuroSolver::KakuroSolverBoard::FindVerticalRestriction(int row, int col) {
  const int height = board.GetHeight();

  for (int i = row; i < height; i++) {
    if (board.GetTileType(i, col) == KakuroTileType::BLOCK) {
      return {
        row,
        col,
        i - row,
        false,
      };
    }
  }
  return {
    row,
    col,
    height - row,
    false,
  };
}


void KakuroSolver::KakuroSolverBoard::RemovePossibility(int row, int col, int value) {
  if (board.IsOnBoard(row, col) && value > 0 && value < 10)
    possibilities[row][col][value] = false;
}
