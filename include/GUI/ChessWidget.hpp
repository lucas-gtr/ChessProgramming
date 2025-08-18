#ifndef GUI_CHESSWIDGET_HPP
#define GUI_CHESSWIDGET_HPP

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QWidget>
#include <cstdint>

#include "Engine/Board.hpp"
#include "Engine/Move.hpp"
#include "GUI/Square.hpp"

class ChessWidget : public QWidget {
public:
  static constexpr int BoardSize = 800;

  const SquareColors LightColors = {QColor(242, 225, 195), QColor(249, 240, 123), QColor(47, 144, 235)};
  const SquareColors DarkColors  = {QColor(195, 160, 130), QColor(226, 207, 89), QColor(27, 118, 204)};

  explicit ChessWidget(QWidget* parent = nullptr);

  void drawBoard(const Board& board);
  void retrieveLegalMoves(const std::vector<Move>& moves);

protected:
  void resizeEvent(QResizeEvent* event) override;
  bool eventFilter(QObject* obj, QEvent* event) override;

private:
  QGraphicsView*  m_chess_view;
  QGraphicsScene* m_scene;

  Square*          m_selectedSquare = nullptr;
  QVector<Square*> m_squares;
  uint64_t         legal_moves[64] = {0};

  void onSquareClicked(Square* square);
};

#endif // GUI_CHESSWIDGET_HPP