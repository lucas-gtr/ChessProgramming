#include <iostream>

#include "GUI/Application.hpp"
#include "GUI/ChessWidget.hpp"

#include "Engine/Board.hpp"
#include "Engine/FENParser.hpp"

int main(int argc, char** argv) {
  Application app(argc, argv);

  ChessWidget* chessWidget = new ChessWidget();
  app.setChessWidget(chessWidget);

  Board initial_board = FEN::parseFEN("r1bk3r/p2pBpNp/n4n2/1p1NP2P/6P1/3P4/P1P1K3/q5b1 w KQkq - 0 1");
  chessWidget->drawBoard(initial_board);
  initial_board.generateMoves();
  chessWidget->retrieveLegalMoves(initial_board.getMoves());

  if(app.run() != 0) {
    std::cerr << "Application failed to run." << std::endl;
    delete chessWidget;
    return EXIT_FAILURE;
  }

  delete chessWidget;
  return EXIT_SUCCESS;
}
