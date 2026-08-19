#include "board.h"
#include "piece.h"
#include <array>
using namespace std;

Board::Board() {reset();}

void Board::reset() {
  grid.fill({});
}

bool Board::isValidPosition(const Shape &shape, int newX, int newY) const {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (shape[i][j] != 0) {
        int targetX = newX + j;
        int targetY = newY + i;

        if (targetX < 0 || targetX >= 10 || targetY >= 20) {
          return false;
        }

        if (targetY >= 0 && grid[targetY][targetX] != 0) {
          return false;
        }
      }
    }
  }
  return true;
}

void Board::lockPiece(const Piece &item) {
  const auto &shape = item.getShape();
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (shape[i][j] != 0) {
        int boardX = item.getX() + j;
        int boardY = item.getY() + i;

        if (boardY >= 0 && boardY < 20 && boardX >= 0 && boardX < 10) {
          grid[boardY][boardX] = shape[i][j];
        }
      }
    }
  }
}

int Board::clearFullLines() {
  int cleared = 0;

  for (int i = 19; i >= 0; --i) {
    bool full = true;
    for (int j = 0; j < 10; ++j) {
      if (grid[i][j] == 0) {
        full = false;
        break;
      }
    }
    
    if (full) {
      ++cleared;
      for (int moveI = i; moveI > 0; --moveI) grid[moveI] = grid[moveI - 1];
      grid[0].fill(0);
      ++i;
    }
  }
  return cleared;
}

int Board::getCell(int r, int c) const {
  return grid[r][c];
}