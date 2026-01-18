#include "KakuroBoard.h"

bool KakuroBoard::ValidateRow(int row, int col){
  if (!IsOnBoard(row, col)){
    throw std::out_of_range("Coordinates are out of range");
  }
  if (board[row][col].type != KakuroTileType::BLOCK && board[row][col].type != KakuroTileType::NUMBER)
    throw std::invalid_argument("Tile is not a block");
  if (board[row][col].horizontal == 0)
    return true;

  int sum = 0;
  for (int c = col; c < width; c++){
    if (board[row][c].type == KakuroTileType::NUMBER || board[row][c].type == KakuroTileType::BLOCK)
      break;
    sum += board[row][c].value;
  }

  return sum == board[row][col].horizontal;
};

bool KakuroBoard::ValidateColumn(int row, int col){
  if (!IsOnBoard(row, col)){
    throw std::out_of_range("Coordinates are out of range");
  }
  if (board[row][col].type != KakuroTileType::BLOCK && board[row][col].type != KakuroTileType::NUMBER)
    throw std::invalid_argument("Tile is not a block");
  if (board[row][col].vertical == 0)
    return true;

  int sum = 0;
  for (int r = row; r < height; r++){
    if (board[r][col].type == KakuroTileType::NUMBER || board[r][col].type == KakuroTileType::BLOCK)
      break;
    sum += board[r][col].value;
  }
  return sum == board[row][col].vertical;
};

bool KakuroBoard::ValidateBoard(){
  for (int row = 0; row < height; row++){
    for (int col = 0; col < width; col++){
      if (board[row][col].type == KakuroTileType::NUMBER) {
        if (!ValidateRow(row, col) || !ValidateColumn(row, col))
          return false;
      }
    }
  }
  return true;
};
