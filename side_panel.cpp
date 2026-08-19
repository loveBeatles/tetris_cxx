#include "side_panel.h"
#include <string>
#include <wx/dcbuffer.h>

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

SidePanel::SidePanel(wxWindow *parent, const Tetris &game) : wxPanel(parent), game(game) {
  SetBackgroundColour(wxColour(20, 20, 20));
  SetBackgroundStyle(wxBG_STYLE_PAINT);

  wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);

  wxStaticText *scoreLabel = new wxStaticText(this, wxID_ANY, "SCORE");
  scoreLabel->SetFont(wxFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
  scoreLabel->SetForegroundColour(*wxWHITE);

  scoreValue = new wxStaticText(this, wxID_ANY, "0");
  scoreValue->SetFont(wxFont(18, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
  scoreValue->SetForegroundColour(wxColour(240, 240, 0));

  wxStaticText *nextLabel = new wxStaticText(this, wxID_ANY, "NEXT PIECES");
  nextLabel->SetFont(wxFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
  nextLabel->SetForegroundColour(*wxWHITE);

  sizer->Add(scoreLabel, 0, wxALIGN_CENTER | wxTOP, 20);
  sizer->Add(scoreValue, 0, wxALIGN_CENTER | wxTOP, 5);
  sizer->Add(nextLabel, 0, wxALIGN_CENTER | wxTOP, 30);

  SetSizer(sizer);

  Bind(wxEVT_PAINT, &SidePanel::onPaint, this);
}

void SidePanel::updateScore(int score) {
  if (scoreValue) {
    scoreValue->SetLabel(std::to_string(score));
  }
  Refresh();
}

void SidePanel::onPaint(wxPaintEvent &evt) {
  wxAutoBufferedPaintDC dc(this);
  
  dc.SetBackground(wxBrush(GetBackgroundColour()));
  dc.Clear();

  const auto &nextQueue = game.getNextQueue();
  int previewBlockSize = 18;
  int startY = 160;

  for (size_t i = 0; i < nextQueue.size(); ++i) {
    const Shape &shape = nextQueue[i];
    int offsetX = 40;
    int offsetY = startY + (i * 90);

    for (int r = 0; r < 4; ++r) {
      for (int c = 0; c < 4; ++c) {
        int val = shape[r][c];

        dc.SetBrush(wxBrush(BLOCK_COLORS[val]));
        dc.SetPen(val != 0 ? wxPen(*wxWHITE, 1) : wxPen(wxColour(50, 50, 50)));

        dc.DrawRectangle(offsetX + c * previewBlockSize, 
                         offsetY + r * previewBlockSize, 
                         previewBlockSize, 
                         previewBlockSize);
      }
    }
  }
}