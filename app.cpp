#include "app.h"
#include "main_frame.h"

wxIMPLEMENT_APP(App);

bool App::OnInit() {
  MainFrame *mainFrame = new MainFrame("Tetris");
  mainFrame->Center();
  mainFrame->Show();
  return true;
}