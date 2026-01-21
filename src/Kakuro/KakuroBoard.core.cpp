#include "KakuroBoard.h"
#include <iostream>
#include "../utils/utils.h"
#include "../utils/colors.h"


using namespace std;

void KakuroTile::PrintValue(int x, int y) {
  // No longer used, but a very ugly and simple value printer for the board
  const std::string fullBlock = "\u2588";
  const std::string lowerHalfBlock = "\u2584";
  const std::string upperHalfBlock = "\u2580";
  const std::string mediumShadow = "\u2592";

  utils::MoveCursor(x, y);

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
      cout << mediumShadow << mediumShadow << mediumShadow;
      utils::MoveCursor(x, y + 1);
      cout << mediumShadow << mediumShadow << mediumShadow;
      break;
  }

}

void KakuroTile::PrintTile(int xOffset, int yOffset) {
  const std::string fullBlock = "\u2588";

  utils::MoveCursor(xOffset, yOffset);

  if (type == KakuroTileType::NUMBER) {
    PrintValue(xOffset, yOffset);

  } else if (type == KakuroTileType::BLOCK) {
    if (horizontal == 0 && vertical == 0) {
      cout << "   ";
      utils::MoveCursor(xOffset, yOffset + 1);
      cout << "   ";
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
  utils::MoveCursor(xOffset + 1, yOffset);
}

KakuroBoard::KakuroBoard(int width, int height) : width(width), height(height) {
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");

  // Create empty board indexed as [row][col]
  board = vector<vector<KakuroTile> >(height, vector<KakuroTile>(width));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::PrintBoard(int xOffset, int yOffset) {
  for (int row = 0; row < height; row++) {
    int yPos = row * 2 + yOffset;
    for (int col = 0; col < width; col++) {
      int xPos = col * 3 + xOffset;
      board[row][col].PrintTile(xPos, yPos);
    }
  }
}

void KakuroBoard::PrintTile(int row, int col, int xOffset, int yOffset, bool selected) {
  if (selected) {
    utils::SetColor(Color::Green);
  }
  else {
    utils::SetColor(Color::White);
  }
  int xPos = col * 3 + xOffset;
  int yPos = row * 2 + yOffset;
  board[row][col].PrintTile(xPos, yPos);
  utils::SetColor(Color::White);
}

void KakuroBoard::SetTileType(int row, int col, KakuroTileType type){
  if (!IsOnBoard(row, col)){
    throw out_of_range("Coordinates are out of range");
  }

  board[row][col].type = type;
  if (type == KakuroTileType::NUMBER) {
    board[row][col].horizontal = 0;
    board[row][col].vertical = 0;
  }
};

void KakuroBoard::SetRowValue(int row, int col, int value){
  if (!IsOnBoard(row, col)){
    throw out_of_range("Coordinates are out of range");
  }
  board[row][col].type = KakuroTileType::BLOCK;
  board[row][col].value = 0;
  board[row][col].horizontal = value;
};

void KakuroBoard::SetColValue(int row, int col, int value){
  if (!IsOnBoard(row, col)){
    throw out_of_range("Coordinates are out of range");
  }
  board[row][col].type = KakuroTileType::BLOCK;
  board[row][col].value = 0;
  board[row][col].vertical = value;
};

void KakuroBoard::SetValue(int row, int col, int value){
  if (!IsOnBoard(row, col)){
    throw out_of_range("Coordinates are out of range");
  }
  board[row][col].value = value;
};

KakuroTileType KakuroBoard::GetTileType(int row, int col) {
  if (!IsOnBoard(row, col)){
    throw out_of_range("GetTileType Coordinates are out of range, row");
  }
  return board[row][col].type;
}

int KakuroBoard::GetHorizontalValue(int row, int col) {
  if (!IsOnBoard(row, col)){
    throw out_of_range("GetHorizontalValue Coordinates are out of range");
  }
  return board[row][col].horizontal;
}

int KakuroBoard::GetVerticalValue(int row, int col) {
  if (!IsOnBoard(row, col)){
    throw out_of_range("GetVerticalValue Coordinates are out of range");
  }
  return board[row][col].vertical;
}

int KakuroBoard::GetValue(int row, int col) {
  if (!IsOnBoard(row, col)){
    throw out_of_range("GetValue Coordinates are out of range");
  }
  return board[row][col].value;
}
