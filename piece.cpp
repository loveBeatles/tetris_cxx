#include "piece.h"
#include <array>
using namespace std;

Piece::Piece(const array<array<int, 4>, 4> &item) : shape(item), x(3), y(0) {}

int Piece::getX() const {
  return x;
}

int Piece::getY() const {
  return y;
}

const Shape &Piece::getShape() const {
  return shape;
}

void Piece::setShape(const Shape &item) {
  shape = item;
}


void Piece::setPosition(int newX, int newY) {
  x = newX;
  y = newY;
}