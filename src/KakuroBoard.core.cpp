#include "KakuroBoard.h"
#include <iostream>
#include "Utils.h"


using namespace std;

void KakuroTile::PrintValue(int x, int y) {
  const char fullBlock = static_cast<char>(219);
  const char lowerHalfBlock = static_cast<char>(220);
  const char upperHalfBlock = static_cast<char>(223);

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

void KakuroTile::PrintTile(int startX, int startY) {
  const char lightShadow = static_cast<char>(176);
  const char darkShadow = static_cast<char>(177);
  const char fullBlock = static_cast<char>(219);
  const char lowerHalfBlock = static_cast<char>(220);
  const char upperHalfBlock = static_cast<char>(223);


  cout << "\033[" << startY << ";" << startX << "H";
  if (type == KakuroTileType::EMPTY) {
    cout << "  ";
    cout << "\033[" << (startY + 1) << ";" << startX << "H";
    cout << "  ";
  }
  else if (type == KakuroTileType::ODD) {
    cout << lightShadow << lightShadow;

    cout << "\033[" << (startY + 1) << ";" << startX << "H";
    cout << lightShadow << lightShadow;
  }
  else if (type == KakuroTileType::EVEN) {
    cout << darkShadow << darkShadow;
    cout << "\033[" << (startY + 1) << ";" << startX << "H";
    cout << darkShadow << darkShadow;
  }
  else if (type == KakuroTileType::VALUE) {
    PrintValue(startX, startY);

  } else if (type == KakuroTileType::BLOCK) {
    cout << "(" << horizontal << "," << vertical << ")";
  }
}

KakuroBoard::KakuroBoard(int width, int height) : height(height), width(width){
  if (width <= 0 || height <= 0)
    throw std::invalid_argument("Width and height must be positive");

  // Create empty maps and values of inputed sizes.
  board = vector<vector<KakuroTile> >(width, vector<KakuroTile>(height));
};

KakuroBoard::~KakuroBoard(){};

void KakuroBoard::PrintBoard(int x, int y) {

  for (int i = 0; i < width; i++){
    int xPos = i * 3 + x;
    for (int j = 0; j < height; j++){
      int yPos = j * 2 + y;
      board[i][j].PrintTile(xPos, yPos);
    }
  }
}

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
