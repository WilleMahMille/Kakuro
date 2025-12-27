#include "kakuro.h"

Kakuro::Kakuro(int width, int height) {
  board = KakuroBoard(width, height);
};

Kakuro::~Kakuro() {
  delete board;
};

void Kakuro::SetTileType(int x, int y, TileType type) {
  board->SetTileType(x, y, type);
};

void Kakuro::SetBlockValue(int x, int y, int value) {
  board->SetBlockValue(x, y, value);
};

void Kakuro::EditValue(int x, int y, int value) {
  board->EditValue(x, y, value);
};
