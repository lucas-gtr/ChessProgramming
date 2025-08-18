#include <QPen>

#include "GUI/Square.hpp"

Square::Square(const QRectF& rect, const SquareColors& colors, int index)
    : QGraphicsRectItem(rect), brushes(colors), selected(false), can_move(false), square_index(index) {
  setBrush(brushes.base);
  setPen(QPen(Qt::NoPen));
  setRect(rect);
  setAcceptHoverEvents(true);
}

void Square::setSelected(bool sel) {
  selected = sel;
  setBrush(sel ? brushes.selected : brushes.base);
}

void Square::setCanMove(bool can_move) {
  this->can_move = can_move;
  setBrush(can_move ? brushes.can_move : brushes.base);
}

bool Square::isSelected() const { return selected; }

bool Square::canMove() const { return can_move; }

void Square::setPiece(PieceType type, PieceColor color) {
  if(type == PieceType::None || color == PieceColor::None) {
    // Supprimer la pièce existante si on veut effacer la case
    if(piece_item) {
      delete piece_item;
      piece_item = nullptr;
    }
    return;
  }

  // Supprimer l'ancienne pièce graphique si elle existe
  if(piece_item) {
    delete piece_item;
    piece_item = nullptr;
  }

  std::string piece_name;
  switch(type) {
  case PieceType::Pawn:
    piece_name = "pawn";
    break;
  case PieceType::Knight:
    piece_name = "knight";
    break;
  case PieceType::Bishop:
    piece_name = "bishop";
    break;
  case PieceType::Rook:
    piece_name = "rook";
    break;
  case PieceType::Queen:
    piece_name = "queen";
    break;
  case PieceType::King:
    piece_name = "king";
    break;
  default:
    throw std::invalid_argument("Invalid piece type");
  }
  std::string color_name = (color == PieceColor::White) ? "w" : "b";
  QString     path       = QString::fromStdString("Resources/Pieces/" + piece_name + "-" + color_name + ".svg");
  piece_item             = new QGraphicsSvgItem(path);
  piece_item->setParentItem(this);

  QRectF rectCase  = rect();
  QRectF rectPiece = piece_item->boundingRect();

  qreal scaleFactor = std::min(rectCase.width() / rectPiece.width(), rectCase.height() / rectPiece.height()) * 0.9;

  piece_item->setScale(scaleFactor);

  qreal offsetX = (rectCase.width() - rectPiece.width() * scaleFactor) / 2.0;
  qreal offsetY = (rectCase.height() - rectPiece.height() * scaleFactor) / 2.0;
  piece_item->setPos(offsetX, offsetY);
}
