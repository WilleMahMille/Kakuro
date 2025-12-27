#pragma once
#include "KakuroBoard.h"


class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  ~KakuroSolver();

  void solve();

private:
  KakuroBoard& board;
};
