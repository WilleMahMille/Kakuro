#include "KakuroBoard.h"

KakuroBoard::KakuroBoard(int width, int height){
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");
  // Create empty maps and values of inputed sizes.
  tileMap = std::vector<std::vector<KakuroTile> >(width, std::vector<KakuroTile>(height, KakuroTile::EMPTY));
  blockMap = std::vector<std::vector<std::pair<int, int> > >(width, std::vector<std::pair<int, int> >(height, std::make_pair(0, 0)));
  board = std::vector<std::vector<int> >(width, std::vector<int>(height, 0));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::SetTileType(int x, int y, KakuroTile type){
  if (!IsOnBoard(x, y)){
    throw std::out_of_range("Coordinates are out of range");
  }
  tileMap[x][y] = type;
};

void KakuroBoard::SetBlockValue(int x, int y, int value, bool horizontal) {
  if (!IsOnBoard(x, y)){
    throw std::out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] !== KakuroTile::BLOCK)
    throw std::invalid_argument("Tile is not a block");
  if(horizontal)
    blockMap[x][y].first = value;
  else
    blockMap[x][y].second = value;
};

void KakuroBoard::EditValue(int x, int y, int value ) {
  if (!IsOnBoard(x, y)){
    throw std::out_of_range("Coordinates are out of range");
  }
  board[x][y] = value;
};
