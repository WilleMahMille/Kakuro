#pragma once
#include "KakuroBoard.h"


class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  ~KakuroSolver();

  void Solve();

private:
  KakuroBoard& board;
};
