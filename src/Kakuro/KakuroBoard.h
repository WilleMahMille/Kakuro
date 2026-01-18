#pragma once
#include <stdio.h>
#include <vector>

enum class KakuroTileType{
  BLOCK = 0,
  NUMBER = 1,
};

class KakuroTile{
public:
  KakuroTile() : type(KakuroTileType::NUMBER), value(0), horizontal(0), vertical(0) {}

  void PrintTile(int startX, int startY);

  KakuroTileType type;
  int value; // Used when type is VALUE
  int horizontal, vertical; // Used when type is BLOCK
private:
  void PrintValue(int x, int y);
};


class KakuroBoard {
public:

  KakuroBoard(int width, int height);
  ~KakuroBoard();

  // print functions
  void PrintBoard(int xOffset, int yOffset);
  void PrintTile(int row, int col, int xOffset = 0, int yOffset = 0, bool selected = false);

  // validation functions
  bool ValidateBoard();
  bool ValidateRow(int row, int col);
  bool ValidateColumn(int row, int col);
  inline bool IsOnBoard(int row, int col) {return row >= 0 && row < height && col >= 0 && col < width; };

  // setters
  void SetTileType(int row, int col, KakuroTileType type);
  void SetHorizontalValue(int row, int col, int value);
  void SetVerticalValue(int row, int col, int value);
  void SetValue(int row, int col, int value);

  // getters
  KakuroTileType GetTileType(int row, int col);
  int GetHorizontalValue(int row, int col);
  int GetVerticalValue(int row, int col);
  int GetValue(int row, int col);
  inline int GetWidth() const { return width; }
  inline int GetHeight() const { return height; }

private:

  int width, height;
  std::vector<std::vector<KakuroTile> > board; // indexed as [row][col]
};
