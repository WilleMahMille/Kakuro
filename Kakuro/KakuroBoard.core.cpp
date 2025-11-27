#include "KakuroBoard.h"


using namespace std;
KakuroBoard::KakuroBoard(int width, int height) : height(height), width(width){
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");

  // Create empty maps and values of inputed sizes.
  tileMap = vector<vector<KakuroTile> >(width, vector<KakuroTile>(height, KakuroTile::EMPTY));
  blockMap = vector<vector<KakuroTileBlock> >(width, vector<KakuroTileBlock>(height));
  board = vector<vector<int> >(width, vector<int>(height, 0));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::SetTileType(int x, int y, KakuroTile type){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  
  tileMap[x][y] = type;
};

void KakuroBoard::SetHorizontalBlockValue(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] !== KakuroTile::BLOCK)
    throw invalid_argument("Tile is not a block");
  blockMap[x][y].horizontal = value;
};

void KakuroBoard::SetVerticalBlockValue(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] !== KakuroTile::BLOCK)
    throw invalid_argument("Tile is not a block");
  blockMap[x][y].vertical = value;
};

void KakuroBoard::SetBlockValue(int x, int y, int horizontal, int vertical) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] !== KakuroTile::BLOCK)
    throw invalid_argument("Tile is not a block");
  blockMap[x][y].horizontal = horizontal;
  blockMap[x][y].vertical = vertical;
};

void KakuroBoard::EditBoardValue(int x, int y, int value ) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  board[x][y] = value;
};
