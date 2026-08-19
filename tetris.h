#pragma once
#include "piece.h"
#include "board.h"
#include <deque>
#include <random>

class Tetris {
public:
  Tetris();
  void reset();

  bool moveLeft();
  bool moveRight();
  bool rotate();
  void step();

  const Board &getBoard() const;
  const Piece &getActivePiece() const;
  const std::deque<Shape> &getNextQueue() const;
  
  int getScore() const;
  bool isGameOver() const;
private:
  Shape getRandomShape();
  bool spawnNextPiece();

  Board board;
  Piece activePiece;
  std::deque<Shape> nextQueue;
  int score;
  bool gameOver;
  std::mt19937 rng{std::random_device{}()};
};