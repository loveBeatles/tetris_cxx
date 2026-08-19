#include "main_frame.h"
#include "game_board.h"
#include "side_panel.h"
#include <wx/wx.h>
using namespace std;

MainFrame::MainFrame(const wxString &title) : wxFrame(nullptr, wxID_ANY, title) {
  SetBackgroundColour(wxColour(20, 20, 20));

  wxBoxSizer *mainSizer = new wxBoxSizer(wxHORIZONTAL);

  gameBoard = new GameBoard(this);
  gameBoard->SetMinSize(wxSize(300, 600));

  wxBoxSizer *rightSizer = new wxBoxSizer(wxVERTICAL);

  sidePanel = new SidePanel(this, gameBoard->getGame());
  sidePanel->SetMinSize(wxSize(180, 500));

  gameBoard->setSidePanel(sidePanel);

  wxButton *startBtn = new wxButton(this, wxID_ANY, "START GAME");
  startBtn->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

  rightSizer->Add(sidePanel, 1, wxEXPAND | wxALL, 5);
  rightSizer->Add(startBtn, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 15);

  mainSizer->Add(gameBoard, 0, wxEXPAND | wxALL, 10);
  mainSizer->Add(rightSizer, 1, wxEXPAND | wxALL, 10);

  SetSizerAndFit(mainSizer);

  startBtn->Bind(wxEVT_BUTTON, [this, startBtn](wxCommandEvent &) {
    gameBoard->restartGame();
  });

  CreateStatusBar();
  SetStatusText("Use WASD or Arrow Keys to play");
}