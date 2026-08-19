cmake_minimum_required(VERSION 3.16)
project(Tetris CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(tetris 
  app.cpp
  main_frame.cpp
  game_board.cpp
  side_panel.cpp
  tetris.cpp
  piece.cpp
  board.cpp
)

target_link_libraries(tetris PRIVATE ${wxWidgets_LIBRARIES})
