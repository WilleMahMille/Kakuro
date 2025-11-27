#pragma once
#include <stdio.h>
#include <vector>

enum class KakuroTile{
  EMPTY = 0,
  ODD = 1,
  EVEN = 2,
  BLOCK = 3,
};

class KakuroBoard{
public:

  KakuroBoard(int width, int height);
  ~KakuroBoard();

  // Functions to edit the board
  void SetTileType(int x, int y, KakuroTile type);
  void SetHorizontalBlockValue(int x, int y, int value);
  void SetVerticalBlockValue(int x, int y, int value);
  void SetBlockValue(int x, int y, int horizontal, int vertical);
  void EditBoardValue(int x, int y, int value);

  // Validation functions
  /**
   * @brief Validates if a row is valid, starting from a given blocked position.
   * @param x The x-coordinate of the blocked position.
   * @param y The y-coordinate of the blocked position.
   * @return True if the row is valid, false otherwise.
   */
  bool ValidateRow(int x, int y);

  /**
   * @brief Validates if a column is valid, starting from a given blocked position.
   * @param x The x-coordinate of the blocked position.
   * @param y The y-coordinate of the blocked position.
   * @return True if the column is valid, false otherwise.
   */
  bool ValidateColumn(int x, int y);

  /**
   * @brief Validates if the entire board is valid.
   * @return True if the board is valid, false otherwise.
   */
  bool ValidateBoard();

private:
  struct KakuroTileBlock{
    int horizontal, vertical;
  };

  int width, height;
  std::vector<std::vector<KakuroTile> > tileMap;
  std::vector<std::vector<KakuroTileBlock > > blockMap;
  std::vector<std::vector<int> > board;
  inline bool IsOnBoard(int x, int y) {return x > 0 && x < width && y > 0 && y < height; };
};
