#include "KakuroBoard.h"

bool KakuroBoard::ValidateRow(int x, int y){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] != KakuroTile::BLOCK)
    throw invalid_argument("Tile is not a block");
  if (tileMap[x][y].first == 0)
    return true;

  int sum = 0;
  for (int i = x; i < width; i++){
    if (tileMap[i][y] == KakuroTile::BLOCK)
      break;
    sum += board[i][y];
  }

  return sum == blockMap[x][y].first;
};

bool KakuroBoard::ValidateColumn(int x, int y){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  if (tileMap[x][y] != KakuroTile::BLOCK)
    throw invalid_argument("Tile is not a block");
  if (tileMap[x][y].second == 0)
    return true;

  int sum = 0;
  for (int i = y; i < height; i++){
    if (tileMap[x][i] == KakuroTile::BLOCK)
      break;
    sum += board[x][i];
  }
  return sum == blockMap[x][y].second;
};

bool KakuroBoard::ValidateBoard(){
  for (int i = 0; i < width; i++){
    for (int j = 0; j < height; j++){
      if (tileMap[i][j] !== KakuroTile::BLOCK)

      if (!ValidateRow(i, j) || !ValidateColumn(i, j))
        return false;
    }
  }
  return true;
};
