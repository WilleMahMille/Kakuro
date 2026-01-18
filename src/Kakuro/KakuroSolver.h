#pragma once
#include "KakuroBoard.h"
#include <vector>



class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  inline ~KakuroSolver() {};

  void Solve();

  inline int GetPossibilities(int row, int col) { return solverBoard.GetPossibilities(row, col); }


private:
// CLASSES AND STRUCTS
  // A restriction is a vertical or horizontal sequence of cells that must sum to a given value.
  struct RestrictionPosition {
    int row, col, length, value;
    bool isHorizontal;
    // Each partition is a bitmask of digits (1-9) that sum to value
    std::vector<int> partitions;
  };
  class KakuroSolverBoard {
  public:
    KakuroSolverBoard(KakuroBoard& board);
    inline ~KakuroSolverBoard() {};
    void RemovePossibilities(int row, int col, int bitmask);
    int GetPossibilities(int row, int col);
    std::vector<RestrictionPosition> InitializeRestrictions();

  private:
    void InitializePossibilities();
    void AddPossibilities(int row, int col);
    RestrictionPosition FindHorizontalRestriction(int row, int col);
    RestrictionPosition FindVerticalRestriction(int row, int col);
    KakuroBoard& board;
    std::vector<std::vector< int > > possibilities;
  };


// MEMBER VARIABLES AND FUNCTIONS
  KakuroBoard& board;

  // update values and possibilities return true if any change was done and false otherwise.
  bool UpdateValues();
  bool UpdatePossibilities(int row, int col);

  // Partition management
  void InitializePartitions();
  std::vector<int> GeneratePartitions(int length, int targetSum);
  bool EliminatePartitions();
  bool IsPartitionValid(const RestrictionPosition& restriction, int partition);
  void UpdatePossibilitiesFromPartitions();
  int ComputeAllowedDigits(const RestrictionPosition& restriction);
  void RemoveDisallowedPossibilities(const RestrictionPosition& restriction, int allowedDigits);

  KakuroSolverBoard solverBoard;
  std::vector<RestrictionPosition> restrictions;

};
