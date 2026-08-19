#pragma once
#include "tetris.h"
#include <wx/wx.h>

class SidePanel : public wxPanel {
public:
  SidePanel(wxWindow *parent, const Tetris &game);
  void updateScore(int score);
private:
  void onPaint(wxPaintEvent &evt);

  const Tetris &game;
  wxStaticText *scoreValue{nullptr};
};