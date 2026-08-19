#pragma once
#include <wx/event.h>
#include <wx/wx.h>
#include <wx/timer.h>
#include "tetris.h"

class SidePanel;

class GameBoard : public wxPanel {
public:
  GameBoard(wxWindow *parent);


  void startGame();
  void restartGame();
  const Tetris &getGame() const;
  Tetris &getGameNonConst();
  void setSidePanel(SidePanel *panel);
private:
  void onPaint(wxPaintEvent &evt);
  void onKeyDown(wxKeyEvent &evt);
  void onTimer(wxTimerEvent &evt);

  Tetris game;
  wxTimer timer;
  SidePanel *sidePanel{nullptr};
  static constexpr int TIMER_INTERVAL_MS = 500;
};