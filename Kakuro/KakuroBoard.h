#pragma once
#include <stdio.h>
#include <vector>

enum class KakuroTile{
  EMPTY = 0,
  ODD = 1,
  EVEN = 2,
  BLOCK = 3,
};

using namespace std;
class KakuroBoard{
public:

  KakuroBoard(int width, int height);
  ~KakuroBoard();

  void SetTileType(int x, int y, KakuroTile type);
  void SetBlockValue(int x, int y, int value, bool horizontal);

  void EditValue(int x, int y, int value);

private:
  int width, height;
  vector<vector<KakuroTile> > tileMap;
  vector<vector<pair<int, int> > > blockMap;
  vector<vector<int> > board;
  inline bool IsOnBoard(int x, int y) {return x > 0 && x < width && y > 0 && y < height; };

};
