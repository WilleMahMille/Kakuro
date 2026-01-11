#pragma once
#include "KakuroBoard.h"
#include <vector>


class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  inline ~KakuroSolver() {};

  void Solve();

private:
  KakuroBoard& board;

  class KakuroSolverBoard {
  public:
    KakuroSolverBoard(KakuroBoard& board);
    inline ~KakuroSolverBoard() {};
    void RemovePossibility(int row, int col, int value);
    std::vector<int> GetPossibilities(int row, int col);
  private:
    void InitializePossibilities();
    void AddPossibilities(int row, int col);
    KakuroBoard& board;
    std::vector<std::vector< std::vector < bool > > > possibilities;
  };

};
