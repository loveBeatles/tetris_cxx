#include "game_board.h"
#include "board.h"
#include "piece.h"
#include "side_panel.h"
#include "tetris.h"
#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/timer.h>
using namespace std;

static const wxColour BLOCK_COLORS[8] = {
    wxColour(30, 30, 30),     // 0: Dark Grey (Empty cell background)
    wxColour(0, 240, 240),    // 1: Cyan (I)
    wxColour(240, 240, 0),    // 2: Yellow (O)
    wxColour(160, 0, 240),    // 3: Purple (T)
    wxColour(0, 240, 0),      // 4: Green (S)
    wxColour(240, 0, 0),      // 5: Red (Z)
    wxColour(0, 0, 240),      // 6: Blue (J)
    wxColour(240, 160, 0)     // 7: Orange (L)
};

const Tetris &GameBoard::getGame() const {
  return game;
}

Tetris &GameBoard::getGameNonConst() {
  return game;
}

void GameBoard::setSidePanel(SidePanel *panel) {
  sidePanel = panel;
}

GameBoard::GameBoard(wxWindow *parent) : wxPanel(parent), timer(this) {
  SetBackgroundStyle(wxBG_STYLE_PAINT);

  Bind(wxEVT_PAINT, &GameBoard::onPaint, this);
  Bind(wxEVT_KEY_DOWN, &GameBoard::onKeyDown, this);
  Bind(wxEVT_TIMER, &GameBoard::onTimer, this);
}

void GameBoard::startGame() {
  SetFocus();
  timer.Start(TIMER_INTERVAL_MS);
}

void GameBoard::restartGame() {
  game.reset();

  if (sidePanel) {
    sidePanel->updateScore(game.getScore());
  }

  Refresh();
  startGame();
}

void GameBoard::onTimer(wxTimerEvent &evt) {
  if (!game.isGameOver()) {
    game.step();
    Refresh();
    if (sidePanel) sidePanel->updateScore(game.getScore());
  } else {
    timer.Stop();
  }
}

void GameBoard::onKeyDown(wxKeyEvent &evt) {
  if (game.isGameOver()) return;

  int keyCode = evt.GetKeyCode();

  switch (keyCode) {
    case 'A': case 'a': case WXK_LEFT:
      game.moveLeft();
      break;
    case 'D': case 'd': case WXK_RIGHT:
      game.moveRight();
      break;
    case 'W': case 'w': case WXK_UP:
      game.rotate();
      break;
    case 'S': case 's': case WXK_DOWN:
      game.step();
      break;
    default:
      evt.Skip();
      break;
  }

  Refresh();
  if (sidePanel) sidePanel->updateScore(game.getScore());
}

void GameBoard::onPaint(wxPaintEvent &evt) {
  wxAutoBufferedPaintDC dc(this);
  dc.Clear();

  wxSize clientSize = GetClientSize();
  int blockWidth = clientSize.x / 10;
  int blockHeight = clientSize.y / 20;

  const Board &board = game.getBoard();
  const Piece &activePiece = game.getActivePiece();

  for (int i = 0; i < 20; ++i) {
    for (int j = 0; j < 10; ++j) {
      int cellValue = board.getCell(i, j);
      dc.SetBrush(BLOCK_COLORS[cellValue]);
      dc.SetPen(wxPen(wxColour(50, 50, 50)));

      dc.DrawRectangle(j * blockWidth, i * blockHeight, blockWidth, blockHeight);
    }
  }

  if (!game.isGameOver()) {
    const Shape &shape = activePiece.getShape();
    int px = activePiece.getX();
    int py = activePiece.getY();

    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        int val = shape[i][j];
        if (val != 0) {
          int boardX = px + j;
          int boardY = py + i;

          if (boardX >= 0 && boardX < 10 && boardY >= 0 && boardY < 20) {
            dc.SetBrush(wxBrush(BLOCK_COLORS[val]));
            dc.SetPen(wxPen(*wxWHITE, 1));

            dc.DrawRectangle(boardX * blockWidth, boardY * blockHeight, blockWidth, blockHeight);
          }
        }
      }
    }
  }

  if (game.isGameOver()) {
    dc.SetTextForeground(*wxRED);
    wxFont font(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    dc.SetFont(font);
    dc.DrawText("GAME OVER", clientSize.x / 4, clientSize.y / 2);
  }
}