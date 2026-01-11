#include "KakuroBoard.h"

bool KakuroBoard::ValidateRow(int x, int y){
  if (!IsOnBoard(x, y)){
    throw std::out_of_range("Coordinates are out of range");
  }
  if (board[x][y].type != KakuroTileType::BLOCK && board[x][y].type != KakuroTileType::NUMBER)
    throw std::invalid_argument("Tile is not a block");
  if (board[x][y].horizontal == 0)
    return true;

  int sum = 0;
  for (int i = x; i < width; i++){
    if (board[i][y].type == KakuroTileType::NUMBER || board[i][y].type == KakuroTileType::BLOCK)
      break;
    sum += board[i][y].value;
  }

  return sum == board[x][y].horizontal;
};

bool KakuroBoard::ValidateColumn(int x, int y){
  if (!IsOnBoard(x, y)){
    throw std::out_of_range("Coordinates are out of range");
  }
  if (board[x][y].type != KakuroTileType::BLOCK && board[x][y].type != KakuroTileType::NUMBER)
    throw std::invalid_argument("Tile is not a block");
  if (board[x][y].vertical == 0)
    return true;

  int sum = 0;
  for (int i = y; i < height; i++){
    if (board[x][i].type == KakuroTileType::NUMBER || board[x][i].type == KakuroTileType::BLOCK)
      break;
    sum += board[x][i].value;
  }
  return sum == board[x][y].vertical;
};

bool KakuroBoard::ValidateBoard(){
  for (int i = 0; i < width; i++){
    for (int j = 0; j < height; j++){
      if (board[i][j].type == KakuroTileType::NUMBER) {
        if (!ValidateRow(i, j) || !ValidateColumn(i, j))
          return false;
      }
    }
  }
  return true;
};
