#pragma once
#include "KakuroBoard.h"
#include <vector>
#include <array>
#include <string_view>
#include <map>
#include <utility>



class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  inline ~KakuroSolver() {};

  void Solve();

private:
// CLASSES AND STRUCTS
  // A restriction is a vertical or horizontal sequence of cells that must sum to a given value.
  struct RestrictionPosition {
    int row, col, length;
    bool isHorizontal;
  };
  class KakuroSolverBoard {
  public:
    KakuroSolverBoard(KakuroBoard& board);
    inline ~KakuroSolverBoard() {};
    void RemovePossibility(int row, int col, int value);
    std::vector<int> GetPossibilities(int row, int col);
    std::vector<RestrictionPosition> InitializeRestrictions();

  private:
    void InitializePossibilities();
    void AddPossibilities(int row, int col);
    RestrictionPosition FindHorizontalRestriction(int row, int col);
    RestrictionPosition FindVerticalRestriction(int row, int col);
    KakuroBoard& board;
    std::vector<RestrictionPosition> ranges;
    std::vector<std::vector< std::vector < bool > > > possibilities;
  };
  struct SumPartitionsElement {
      int parts;
      int value;
      // represented as a bitmask
      int partitions;
  };


// MEMBER VARIABLES AND FUNCTIONS
  KakuroBoard& board;

  void CheckSumPartitions();
  void RemoveSumPartition(const RestrictionPosition& restriction, int partition);

  KakuroSolverBoard solverBoard;

// CONSTANTS
  inline static const std::map<std::pair<int, int>, int> sumPartitions = {
        // Key: {length, value}, Value: partition
        {{2, 3}, (1 << 1) | (1 << 2)},
        {{2, 4}, (1 << 1) | (1 << 3)},
        {{2, 16}, (1 << 7) | (1 << 9)},
        {{2, 17}, (1 << 8) | (1 << 9)},
        {{3, 6}, (1 << 1) | (1 << 2) | (1 << 3)},
        {{3, 7}, (1 << 1) | (1 << 2) | (1 << 4)},
        {{3, 23}, (1 << 6) | (1 << 8) | (1 << 9)},
        {{3, 24}, (1 << 7) | (1 << 8) | (1 << 9)},
        {{4, 10}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4)},
        {{4, 11}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 5)},
        {{4, 29}, (1 << 5) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{4, 30}, (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{5, 15}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5)},
        {{5, 16}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 6)},
        {{5, 34}, (1 << 4) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{5, 35}, (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{6, 21}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6)},
        {{6, 22}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 7)},
        {{6, 38}, (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{6, 39}, (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{7, 28}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)},
        {{7, 29}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 8)},
        {{7, 41}, (1 << 2) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{7, 42}, (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 36}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8)},
        {{8, 37}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 9)},
        {{8, 38}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 8) | (1 << 9)},
        {{8, 39}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 40}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 41}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 42}, (1 << 1) | (1 << 2) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 43}, (1 << 1) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{8, 44}, (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)},
        {{9, 45}, (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9)}
    };
};
