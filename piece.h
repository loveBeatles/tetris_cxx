#pragma once
#include <array>

typedef std::array<std::array<int, 4>, 4> Shape;

struct Tetromino {
    static constexpr Shape I = {{
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0},
        {0, 1, 0, 0}
    }};
    static constexpr Shape O = {{
        {0, 2, 2, 0},
        {0, 2, 2, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }};
    static constexpr Shape T = {{
        {0, 3, 3, 3},
        {0, 0, 3, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }};
    static constexpr Shape S = {{
        {0, 0, 4, 4},
        {0, 4, 4, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }};
    static constexpr Shape Z = {{
        {0, 5, 5, 0},
        {0, 0, 5, 5},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }};
    static constexpr Shape J = {{
        {0, 6, 0, 0},
        {0, 6, 0, 0},
        {6, 6, 0, 0},
        {0, 0, 0, 0}
    }};
    static constexpr Shape L = {{
        {0, 7, 0, 0},
        {0, 7, 0, 0},
        {0, 7, 7, 0},
        {0, 0, 0, 0}
    }};

    static constexpr std::array<Shape, 7> ALL = { I, O, T, S, Z, J, L };
};

class Piece {
public:
  Piece(const Shape &item);
  Piece() = default;

  int getX() const;
  int getY() const;
  void setPosition(int newX, int newY);

  const Shape &getShape() const;
  void setShape(const Shape &item);
private:
  Shape shape;
  int x;
  int y;
};