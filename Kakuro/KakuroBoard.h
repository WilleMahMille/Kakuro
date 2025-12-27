#pragma once
#include <stdio.h>
#include <vector>

enum class KakuroTile{
  EMPTY = 0,
  ODD = 1,
  EVEN = 2,
  VALUE = 3,
  BLOCK = 4,
};

struct KakuroTileValue{
  int horizontal, vertical;
};

class KakuroBoard {
public:

  KakuroBoard(int width, int height);
  ~KakuroBoard();

  // Functions to edit the board
  void setTileType(int x, int y, KakuroTile type);
  void setHorizontalBlockValue(int x, int y, int value);
  void setVerticalBlockValue(int x, int y, int value);
  void setBlockValue(int x, int y, int horizontal, int vertical);
  void editBoardValue(int x, int y, int value);
  inline std::vector<std::vector<KakuroTile> > getTileMap() const { return tileMap; };
  inline std::vector<std::vector<KakuroTileValue> > getBlockMap() const { return blockMap; };
  inline std::vector<std::vector<int> > getBoard() const { return board; };

  // Validation functions
  /**
   * @brief Validates if a row is valid, starting from a given blocked position.
   * @param x The x-coordinate of the blocked position.
   * @param y The y-coordinate of the blocked position.
   * @return True if the row is valid, false otherwise.
   */
  bool validateRow(int x, int y);

  /**
   * @brief Validates if a column is valid, starting from a given blocked position.
   * @param x The x-coordinate of the blocked position.
   * @param y The y-coordinate of the blocked position.
   * @return True if the column is valid, false otherwise.
   */
  bool validateColumn(int x, int y);

  /**
   * @brief Validates if the entire board is valid.
   * @return True if the board is valid, false otherwise.
   */
  bool validateBoard();

private:


  int width, height;
  std::vector<std::vector<KakuroTile> > tileMap;
  std::vector<std::vector<KakuroTileValue > > blockMap;
  std::vector<std::vector<int> > board;
  inline bool isOnBoard(int x, int y) {return x > 0 && x < width && y > 0 && y < height; };
};
