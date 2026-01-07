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
  KakuroTile() : type(KakuroTileType::EMPTY), value(0), horizontal(0), vertical(0) {}

  KakuroTileType type;
  int value; // Used when type is VALUE
  int horizontal, vertical; // Used when type is BLOCK
};


class KakuroBoard {
public:

  KakuroBoard(int width, int height);
  ~KakuroBoard();

  // Functions to edit board layout
  void AddRow();
  void AddColumn();

  // Functions to edit the board
  void setTileType(int x, int y, KakuroTileType type);
  void setBlockHorizontal(int x, int y, int value);
  void setBlockVertical(int x, int y, int value);
  void setBlockValue(int x, int y, int horizontal, int vertical);
  void setValue(int x, int y, int value);
  inline std::vector<std::vector<KakuroTile> > getBoard() const { return board; };

  bool validateBoard();
  bool validateRow(int x, int y);
  bool validateColumn(int x, int y);

private:


  int width, height;
  std::vector<std::vector<KakuroTile> > board; // first index is column, second is row, so [x][y]
  inline bool isOnBoard(int x, int y) {return x > 0 && x < width && y > 0 && y < height; };
};
