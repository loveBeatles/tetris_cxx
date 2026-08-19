#include "tetris.h"
#include "piece.h"
#include <deque>
#include <random>
using namespace std;

Tetris::Tetris() : score(0), gameOver(false) {
  while(nextQueue.size() < 3) {
    nextQueue.push_back(getRandomShape());
  }

  spawnNextPiece();
}

void Tetris::reset() {
  board.reset();
  score = 0;
  gameOver = false;
  nextQueue.clear();
  while (nextQueue.size() < 3) {
    nextQueue.push_back(getRandomShape());
  }

  spawnNextPiece();
}

Shape Tetris::getRandomShape() {
  std::uniform_int_distribution<int> dist(0, 6);
  return Tetromino::ALL[dist(rng)];
}

bool Tetris::spawnNextPiece() {
  Shape nextShape = nextQueue.front();
  nextQueue.pop_front();
  nextQueue.push_back(getRandomShape());

  activePiece = Piece(nextShape);

  if (!board.isValidPosition(activePiece.getShape(), activePiece.getX(), activePiece.getY())) {
    gameOver = true;
    return false;
  }

  return true;
}

bool Tetris::moveLeft() {
  if (gameOver) return false;
  if (board.isValidPosition(activePiece.getShape(), activePiece.getX() - 1, activePiece.getY())) {
    activePiece.setPosition(activePiece.getX() - 1, activePiece.getY());
    return true;
  }

  return false;
}

bool Tetris::moveRight() {
  if (gameOver) return false;
  if (board.isValidPosition(activePiece.getShape(), activePiece.getX() + 1, activePiece.getY())) {
    activePiece.setPosition(activePiece.getX() + 1, activePiece.getY());
    return true;
  }

  return false;
}

bool Tetris::rotate() {
  if (gameOver) return false;
  Shape temp = activePiece.getShape();

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      temp[i][j] = activePiece.getShape()[3-j][i];
    }
  }

  if (board.isValidPosition(temp, activePiece.getX(), activePiece.getY())) {
    activePiece.setShape(temp);
    return true;
  }
  
  return false;
}

void Tetris::step() {
  if (gameOver) return;

  if (board.isValidPosition(activePiece.getShape(), activePiece.getX(), activePiece.getY() + 1)) {
    activePiece.setPosition(activePiece.getX(), activePiece.getY() + 1);
  } else {
    board.lockPiece(activePiece);
    int cleared = board.clearFullLines();

    switch (cleared) {
      case 1: score += 100; break;
      case 2: score += 300; break;
      case 3: score += 500; break;
      case 4: score += 800; break;
    }

    spawnNextPiece();
  }
}

const Board &Tetris::getBoard() const {
  return board;
}

const Piece &Tetris::getActivePiece() const {
  return activePiece;
}

const deque<Shape> &Tetris::getNextQueue() const {
  return nextQueue;
}

int Tetris::getScore() const {
  return score;
}

bool Tetris::isGameOver() const {
  return gameOver;
}