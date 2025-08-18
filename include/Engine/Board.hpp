#ifndef ENGINE_BOARD_HPP
#define ENGINE_BOARD_HPP

#include <cstdint>
#include <vector>

#include "Engine/Move.hpp"

enum class PieceColor { None, White, Black };

enum class PieceType { None, Pawn, Knight, Bishop, Rook, Queen, King };

class Board {
private:
  uint64_t m_white_pieces = 0;
  uint64_t m_black_pieces = 0;

  uint64_t m_white_pawns   = 0;
  uint64_t m_white_knights = 0;
  uint64_t m_white_bishops = 0;
  uint64_t m_white_rooks   = 0;
  uint64_t m_white_queens  = 0;
  uint64_t m_white_king    = 0;

  uint64_t m_black_pawns   = 0;
  uint64_t m_black_knights = 0;
  uint64_t m_black_bishops = 0;
  uint64_t m_black_rooks   = 0;
  uint64_t m_black_queens  = 0;
  uint64_t m_black_king    = 0;

  PieceColor m_turn = PieceColor::White;

  uint8_t m_en_passant      = 0;
  uint8_t m_castling_rights = 0;
  uint8_t m_halfmove_clock  = 0;
  uint8_t m_fullmove_number = 0;

  std::vector<Move> m_moves;
  uint64_t          m_knight_moves[64] = {0};

  void addPawnMoves(uint64_t pawns, uint64_t moves, int shift);

public:
  Board();

  void initializeKnightMoves();

  void setPiece(uint8_t square, PieceType type, PieceColor color);
  void setTurn(PieceColor color) { m_turn = color; }
  void setEnPassant(uint8_t square);
  void setCastlingRights(bool white_king_side, bool white_queen_side, bool black_king_side, bool black_queen_side);
  void setHalfmoveClock(uint8_t clock) { m_halfmove_clock = clock; }
  void setFullmoveNumber(uint8_t number) { m_fullmove_number = number; }

  PieceType  getPieceType(uint8_t square) const;
  PieceColor getPieceColor(uint8_t square) const;

  const std::vector<Move>& getMoves() { return m_moves; }

  void generateMoves();

  void generatePawnMoves();
  void generateKnightMoves();
  void generateBishopMoves();
  void generateRookMoves();
  void generateQueenMoves();
  void generateKingMoves();
};

#endif // ENGINE_BOARD_HPP