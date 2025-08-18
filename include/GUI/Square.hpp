#ifndef GUI_SQUARE_HPP
#define GUI_SQUARE_HPP

#include <QBrush>
#include <QGraphicsRectItem>
#include <QGraphicsSvgItem>

#include "Engine/Board.hpp"

struct SquareColors {
  QBrush base;
  QBrush selected;
  QBrush can_move;

  SquareColors(const QColor& base_color, const QColor& selected_color, const QColor& can_move_color)
      : base(base_color), selected(selected_color), can_move(can_move_color) {}
};

class Square : public QGraphicsRectItem {
public:
  Square(const QRectF& rect, const SquareColors& colors, int index);

  void setSelected(bool sel);
  void setCanMove(bool can_move);
  void setPiece(PieceType type, PieceColor color);

  bool isSelected() const;
  bool canMove() const;

  int getIndex() const { return square_index; }

private:
  SquareColors      brushes;
  QGraphicsSvgItem* piece_item = nullptr;

  uint8_t square_index = 0; // Index of the square on the board (0-63)

  bool selected = false;
  bool can_move = false;
};

#endif // GUI_SQUARE_HPP