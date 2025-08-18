#include <QApplication>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
#include <iostream>

#include "Engine/Board.hpp"
#include "Engine/FENParser.hpp"
#include "GUI/ChessWidget.hpp"

ChessWidget::ChessWidget(QWidget* parent) : QWidget(parent) {
  m_scene = new QGraphicsScene(this);
  m_scene->setSceneRect(0, 0, BoardSize, BoardSize);

  const int squareSize = BoardSize / 8;
  for(int row = 0; row < 8; ++row) {
    for(int col = 0; col < 8; ++col) {
      bool    isDark = (row + col) % 2 != 0;
      int     index  = row * 8 + col;
      QRectF  rect(0, 0, squareSize, squareSize);
      Square* square = new Square(rect, isDark ? DarkColors : LightColors, index);

      square->setPos(col * squareSize, row * squareSize);

      m_scene->addItem(square);
      m_squares.push_back(square);

      square->setAcceptHoverEvents(true);
    }
  }

  m_chess_view = new QGraphicsView(m_scene);
  m_chess_view->setMinimumSize(BoardSize, BoardSize);
  m_chess_view->setFrameStyle(QFrame::NoFrame);
  m_chess_view->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  m_chess_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  m_chess_view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

  auto* FEN_layout = new QHBoxLayout();
  FEN_layout->setContentsMargins(10, 10, 10, 10);

  auto* fen_input = new QLineEdit();
  fen_input->setPlaceholderText("Enter FEN string");

  auto* draw_button = new QPushButton("Draw Board");

  FEN_layout->addWidget(fen_input);
  FEN_layout->addWidget(draw_button);

  connect(draw_button, &QPushButton::clicked, this, [this, fen_input]() {
    try {
      std::cout << "Parsing FEN: " << fen_input->text().toStdString() << std::endl;
      Board board = FEN::parseFEN(fen_input->text().toStdString());
      drawBoard(board);
    } catch(const std::exception& e) {
      qWarning() << "Error parsing FEN:" << e.what();
    }
  });

  auto* layout = new QVBoxLayout(this);
  layout->addWidget(m_chess_view);
  layout->addLayout(FEN_layout);
  layout->addStretch();
  layout->setContentsMargins(0, 0, 0, 0);

  m_scene->installEventFilter(this);
}

void ChessWidget::drawBoard(const Board& board) {
  for(uint8_t i = 0; i < 64; ++i) {
    PieceType  type  = board.getPieceType(i);
    PieceColor color = board.getPieceColor(i);
    m_squares[i]->setPiece(type, color);
  }
}

void ChessWidget::resizeEvent(QResizeEvent* event) {
  QWidget::resizeEvent(event);
  int size = std::min(m_chess_view->width(), m_chess_view->height());
  m_chess_view->setFixedSize(size, size);
  m_chess_view->scene()->setSceneRect(0, 0, size, size);
}

void ChessWidget::retrieveLegalMoves(const std::vector<Move>& moves) {
  for(auto& move : moves) {
    if(move.from < 64 && move.to < 64) {
      legal_moves[move.from] |= (1ULL << move.to);
    } else {
      std::cerr << "Invalid move from " << static_cast<int>(move.from) << " to " << static_cast<int>(move.to)
                << std::endl;
    }
  }
}

bool ChessWidget::eventFilter(QObject* obj, QEvent* event) {
  if(obj == m_scene && event->type() == QEvent::GraphicsSceneMousePress) {
    auto*          mouseEvent = static_cast<QGraphicsSceneMouseEvent*>(event);
    QGraphicsItem* item       = m_scene->itemAt(mouseEvent->scenePos(), QTransform());
    item                      = item->parentItem();
    if(item == nullptr) {
      onSquareClicked(nullptr);
      return false;
    }
    auto* square = dynamic_cast<Square*>(item);
    if(square) {
      onSquareClicked(square);
      return true;
    }
  }
  return QWidget::eventFilter(obj, event);
}

void ChessWidget::onSquareClicked(Square* square) {
  auto showLegalMoves = [&](int index, bool canMove) {
    uint64_t mask = legal_moves[index];
    while(mask) {
      int toSquare = __builtin_ctzll(mask);
      mask &= mask - 1;
      m_squares[toSquare]->setCanMove(canMove);
    }
  };

  if(m_selectedSquare) {
    showLegalMoves(m_selectedSquare->getIndex(), false);
    m_selectedSquare->setSelected(false);
  }

  if(!square || square == m_selectedSquare) {
    m_selectedSquare = nullptr;
    return;
  }

  m_selectedSquare = square;
  m_selectedSquare->setSelected(true);
  showLegalMoves(m_selectedSquare->getIndex(), true);
}
