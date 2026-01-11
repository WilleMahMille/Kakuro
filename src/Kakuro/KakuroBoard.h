#pragma once
#include <stdio.h>
#include <vector>

enum class KakuroTileType{
  EMPTY = 0,
  ODD = 1,
  EVEN = 2,
  VALUE = 3,
  BLOCK = 4,
};

class KakuroTile{
public:
  KakuroTile() : type(KakuroTileType::BLOCK), value(0), horizontal(0), vertical(0) {}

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
  void PrintTile(int tileX, int tileY, int xOffset = 0, int yOffset = 0, bool selected = false);

  // validation functions
  bool ValidateBoard();
  bool ValidateRow(int x, int y);
  bool ValidateColumn(int x, int y);

  // setters
  void SetTileType(int x, int y, KakuroTileType type);
  void SetHorizontalValue(int x, int y, int value);
  void SetVerticalValue(int x, int y, int value);
  void SetValue(int x, int y, int value);

  // getters
  KakuroTileType GetTileType(int x, int y);
  int GetHorizontalValue(int x, int y);
  int GetVerticalValue(int x, int y);
  int GetValue(int x, int y);
  inline int GetWidth() const { return width; }
  inline int GetHeight() const { return height; }

private:

  int width, height;
  std::vector<std::vector<KakuroTile> > board; // first index is column, second is row, so [x][y]
  inline bool IsOnBoard(int x, int y) {return x >= 0 && x < width && y >= 0 && y < height; };
};
