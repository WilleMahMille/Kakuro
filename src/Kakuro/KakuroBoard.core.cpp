#include "KakuroBoard.h"
#include <iostream>
#include "../utils/utils.h"
#include "../utils/colors.h"


using namespace std;

void KakuroTile::PrintValue(int x, int y) {
  const std::string fullBlock = "\u2588";
  const std::string lowerHalfBlock = "\u2584";
  const std::string upperHalfBlock = "\u2580";

  utils::MoveCursor(x, y);
  cout << " ";

  switch(value) {
    case 1:
    cout << " " << fullBlock << " ";
    utils::MoveCursor(x, y + 1);
    cout << " " << fullBlock;
    break;
    case 2:
    cout << " " << upperHalfBlock << fullBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << fullBlock << lowerHalfBlock;
    break;
    case 3:
    cout << " " << upperHalfBlock << fullBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << lowerHalfBlock << fullBlock;
    break;
    case 4:
    cout << " " << fullBlock << lowerHalfBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << " " << fullBlock;
    break;
    case 5:
    cout << " " << fullBlock << upperHalfBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << lowerHalfBlock << fullBlock;
    break;
    case 6:
    cout << " " << fullBlock << upperHalfBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << fullBlock << fullBlock;
    break;
    case 7:
    cout << " " << upperHalfBlock << fullBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << fullBlock << " ";
    break;
    case 8:
    cout << " " <<fullBlock << fullBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << fullBlock << fullBlock;
    break;
    case 9:
    cout << " " <<fullBlock << fullBlock;
    utils::MoveCursor(x, y + 1);
    cout << " " << lowerHalfBlock << fullBlock;
    break;
    default:
      cout << "   ";
      utils::MoveCursor(x, y + 1);
      cout << "   ";
  }

}

void KakuroTile::PrintTile(int xOffset, int yOffset) {
  const std::string lightShadow = "\u2591";
  const std::string mediumShadow = "\u2592";
  const std::string darkShadow = "\u2593";
  const std::string fullBlock = "\u2588";
  const std::string lowerHalfBlock = "\u2584";
  const std::string upperHalfBlock = "\u2580";


  utils::MoveCursor(xOffset, yOffset);

  if (type == KakuroTileType::EMPTY) {
    cout << lightShadow << lightShadow << lightShadow;
    utils::MoveCursor(xOffset, yOffset + 1);
    cout << lightShadow << lightShadow << lightShadow;
  }
  else if (type == KakuroTileType::ODD) {
    cout << mediumShadow << mediumShadow << mediumShadow;
    utils::MoveCursor(xOffset, yOffset + 1);
    cout << mediumShadow << mediumShadow << mediumShadow;
  }
  else if (type == KakuroTileType::EVEN) {
    cout << darkShadow << darkShadow << darkShadow;
    utils::MoveCursor(xOffset, yOffset + 1);
    cout << darkShadow << darkShadow << darkShadow;
  }
  else if (type == KakuroTileType::VALUE) {
    PrintValue(xOffset, yOffset);

  } else if (type == KakuroTileType::BLOCK) {
    if (horizontal == 0 && vertical == 0) {
      cout << fullBlock << fullBlock << fullBlock;
      utils::MoveCursor(xOffset, yOffset + 1);
      cout << fullBlock << fullBlock << fullBlock;
    }
    else {
      if (horizontal > 0){
        cout << "\\";
        cout << to_string(horizontal);
        if (horizontal < 10)
          cout << " ";
      }
      else {
        cout <<" \\ ";
      }
      utils::MoveCursor(xOffset, yOffset + 1);

      if (vertical > 0){
        if (vertical < 10)
          cout << " ";
        cout << to_string(vertical);
        cout << "\\";
      }
      else {
        cout << " \\ ";
      }
    }
  }
  utils::MoveCursor(xOffset, yOffset);
}

KakuroBoard::KakuroBoard(int width, int height) : height(height), width(width){
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");

  // Create empty maps and values of inputed sizes.
  board = vector<vector<KakuroTile> >(width, vector<KakuroTile>(height));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::PrintBoard(int xOffset, int yOffset) {

  for (int i = 0; i < width; i++){
    int xPos = i * 3 + xOffset;
    for (int j = 0; j < height; j++){
      int yPos = j * 2 + yOffset;
      board[i][j].PrintTile(xPos, yPos);
    }
  }
}

void KakuroBoard::PrintTile(int tileX, int tileY, int xOffset, int yOffset, bool selected) {
  if (selected) {
    utils::SetColor(Color::Green);
  }
  else {
    utils::SetColor(Color::White);
  }
  int xPos = tileX * 3 + xOffset;
  int yPos = tileY * 2 + yOffset;
  board[tileX][tileY].PrintTile(xPos, yPos);
  utils::SetColor(Color::White);
}

void KakuroBoard::SetTileType(int x, int y, KakuroTileType type){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }

  board[x][y].type = type;
};

void KakuroBoard::SetHorizontalValue(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  board[x][y].type = KakuroTileType::BLOCK;
  board[x][y].value = 0;
  board[x][y].horizontal = value;
};

void KakuroBoard::SetVerticalValue(int x, int y, int value){
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  board[x][y].type = KakuroTileType::BLOCK;
  board[x][y].value = 0;
  board[x][y].vertical = value;
};

void KakuroBoard::SetValue(int x, int y, int value ) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  board[x][y].value = value;
};

KakuroTileType KakuroBoard::GetTileType(int x, int y) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  return board[x][y].type;
}

int KakuroBoard::GetHorizontalValue(int x, int y) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  return board[x][y].horizontal;
}

int KakuroBoard::GetVerticalValue(int x, int y) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  return board[x][y].vertical;
}

int KakuroBoard::GetValue(int x, int y) {
  if (!IsOnBoard(x, y)){
    throw out_of_range("Coordinates are out of range");
  }
  return board[x][y].value;
}
