#pragma once
#include "game_board.h"
#include "side_panel.h"
#include <wx/wx.h>

class MainFrame : public wxFrame {
public:
  MainFrame(const wxString &title);
private:
  GameBoard *gameBoard{nullptr};
  SidePanel *sidePanel{nullptr};
};