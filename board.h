#pragma once
#include "piece.h"
#include <array>

class Board {
public:
  Board();

  void reset();
  void lockPiece(const Piece &item);

  bool isValidPosition(const Shape &shape, int newX, int newY) const;

  int clearFullLines();
  int getCell(int r, int c) const;
private:
  std::array<std::array<int, 10>, 20> grid;
};