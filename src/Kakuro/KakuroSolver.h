#pragma once
#include "KakuroBoard.h"
#include <vector>



class KakuroSolver {
public:
  KakuroSolver(KakuroBoard& board);
  inline ~KakuroSolver() {};

  void SolveAll();
  bool SolveStep();

  inline int GetPossibilities(int row, int col) { return solverBoard.GetPossibilities(row, col); }
  void PrintBoardWithPossibilities(bool includePartitions = false);


private:
// CLASSES AND STRUCTS
  // A restriction is a vertical or horizontal sequence of cells that must sum to a given value.
  struct BoardRestriction {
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
    std::vector<BoardRestriction> InitializeRestrictions();
    std::vector<int> GeneratePartitions(int length, int targetSum);

  private:
    void InitializePossibilities();
    void AddPossibilities(int row, int col);
    BoardRestriction FindRestriction(int startRow, int startCol, bool isHorizontal);
    KakuroBoard& board;
    std::vector<std::vector< int > > possibilities;
  };


// MEMBER VARIABLES AND FUNCTIONS

// Functions
  // update values and possibilities return true if any change was done and false otherwise.
  bool UpdateValues();


  // Partition management
  bool IsPartitionValid(const BoardRestriction& restriction, int partition);
  void UpdatePossibilitiesFromPartitions();
  int ComputeAllowedDigits(const BoardRestriction& restriction);
  void RemoveDisallowedPossibilities(const BoardRestriction& restriction, int allowedDigits);

  // Elimination
  bool EliminatePossibilities();
  bool EliminatePartitions();
  bool EliminateIncompatibleDigits();

  // Other funcitons
  bool CheckDigitCompatibility(const BoardRestriction& restriction, int digit, int cellIdx);

// member variables
  KakuroBoard& board;
  KakuroSolverBoard solverBoard;
  std::vector<BoardRestriction> restrictions;

};
