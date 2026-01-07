#include "KakuroBoard.h"


using namespace std;

KakuroBoard::KakuroBoard(int width, int height) : height(height), width(width){
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");

  // Create empty maps and values of inputed sizes.
  board = vector<vector<KakuroTile> >(width, vector<KakuroTile>(height));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::AddRow(){
  for (int i = 0; i < width; i++) {
    board[i].push_back(KakuroTile());
  }
}

void KakuroBoard::AddColumn() {
  board.push_back(vector<KakuroTile>(height));
}


void KakuroBoard::SetTileType(int x, int y, KakuroTileType type){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }

  board[x][y].type = type;
};

void KakuroBoard::SetBlockHorizontal(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (board[x][y].type != KakuroTileType::BLOCK)
    throw invalid_argument("Tile is not a block");
  board[x][y].horizontal = value;
};

void KakuroBoard::SetBlockVertical(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (board[x][y].type != KakuroTileType::BLOCK)
    throw invalid_argument("Tile is not a block");
  board[x][y].vertical = value;
};

void KakuroBoard::SetBlockValue(int x, int y, int horizontal, int vertical) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (board[x][y].type != KakuroTileType::BLOCK)
    throw invalid_argument("Tile is not a block");
  board[x][y].horizontal = horizontal;
  board[x][y].vertical = vertical;
};

void KakuroBoard::SetValue(int x, int y, int value ) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  board[x][y].value = value;
};
