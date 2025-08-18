#include <cstdint>
#include <stdexcept>

#include "Engine/Board.hpp"

Board::Board() { initializeKnightMoves(); }

void Board::initializeKnightMoves() {
  static const int knightDx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
  static const int knightDy[8] = {2, 1, -1, -2, -2, -1, 1, 2};

  for(int sq = 0; sq < 64; ++sq) {
    uint64_t mask = 0;
    int      file = sq & 7;
    int      rank = sq >> 3;
    for(int k = 0; k < 8; ++k) {
      int toFile = file + knightDx[k];
      int toRank = rank + knightDy[k];
      if(toFile < 0 || toFile > 7 || toRank < 0 || toRank > 7)
        continue;
      mask |= 1ULL << ((toRank << 3) | toFile);
    }
    m_knight_moves[sq] = mask;
  }
}

void Board::setPiece(uint8_t square, PieceType type, PieceColor color) {
  if(square >= 64) {
    throw std::out_of_range("Square index must be between 0 and 63.");
  }
  uint64_t mask = 1ULL << square;
  if(color == PieceColor::White) {
    m_white_pieces |= mask;

    switch(type) {
    case PieceType::Pawn:
      m_white_pawns |= mask;
      break;
    case PieceType::Knight:
      m_white_knights |= mask;
      break;
    case PieceType::Bishop:
      m_white_bishops |= mask;
      break;
    case PieceType::Rook:
      m_white_rooks |= mask;
      break;
    case PieceType::Queen:
      m_white_queens |= mask;
      break;
    case PieceType::King:
      m_white_king |= mask;
      break;
    default:
      break;
    }
  } else {
    m_black_pieces |= mask;

    switch(type) {
    case PieceType::Pawn:
      m_black_pawns |= mask;
      break;
    case PieceType::Knight:
      m_black_knights |= mask;
      break;
    case PieceType::Bishop:
      m_black_bishops |= mask;
      break;
    case PieceType::Rook:
      m_black_rooks |= mask;
      break;
    case PieceType::Queen:
      m_black_queens |= mask;
      break;
    case PieceType::King:
      m_black_king |= mask;
      break;
    default:
      break;
    }
  }
}

PieceType Board::getPieceType(uint8_t square) const {
  if(square >= 64) {
    throw std::out_of_range("Square index must be between 0 and 63.");
  }
  uint64_t mask = 1ULL << square;

  if((m_white_pawns | m_black_pawns) & mask)
    return PieceType::Pawn;
  if((m_white_knights | m_black_knights) & mask)
    return PieceType::Knight;
  if((m_white_bishops | m_black_bishops) & mask)
    return PieceType::Bishop;
  if((m_white_rooks | m_black_rooks) & mask)
    return PieceType::Rook;
  if((m_white_queens | m_black_queens) & mask)
    return PieceType::Queen;
  if((m_white_king | m_black_king) & mask)
    return PieceType::King;

  return PieceType::None;
}

PieceColor Board::getPieceColor(uint8_t square) const {
  if(square >= 64) {
    throw std::out_of_range("Square index must be between 0 and 63.");
  }
  uint64_t mask = 1ULL << square;

  if(m_white_pieces & mask)
    return PieceColor::White;
  if(m_black_pieces & mask)
    return PieceColor::Black;

  return PieceColor::None;
}

void Board::setEnPassant(uint8_t square) {
  if(square >= 64) {
    throw std::out_of_range("Square index must be between 0 and 63.");
  }
  m_en_passant = square;
}

void Board::setCastlingRights(bool white_king_side, bool white_queen_side, bool black_king_side,
                              bool black_queen_side) {
  m_castling_rights = 0;
  if(white_king_side)
    m_castling_rights |= 0b0001;
  if(white_queen_side)
    m_castling_rights |= 0b0010;
  if(black_king_side)
    m_castling_rights |= 0b0100;
  if(black_queen_side)
    m_castling_rights |= 0b1000;
}

void Board::generateMoves() {
  m_moves.clear();
  m_moves.reserve(256);

  generatePawnMoves();
  generateKnightMoves();
}

void Board::generatePawnMoves() {
  constexpr uint64_t NOT_FILE_A = 0xfefefefefefefefeULL;
  constexpr uint64_t NOT_FILE_H = 0x7f7f7f7f7f7f7f7fULL;
  constexpr uint64_t RANK_2     = 0x00FF000000000000ULL;
  constexpr uint64_t RANK_7     = 0x000000000000FF00ULL;

  uint64_t pawns          = (m_turn == PieceColor::White) ? m_white_pawns : m_black_pawns;
  uint64_t ownPieces      = (m_turn == PieceColor::White) ? m_white_pieces : m_black_pieces;
  uint64_t opponentPieces = (m_turn == PieceColor::White) ? m_black_pieces : m_white_pieces;
  uint64_t empty          = ~(ownPieces | opponentPieces);

  if(m_turn == PieceColor::Black) {
    uint64_t singlePush = (pawns << 8) & empty;
    addPawnMoves(pawns, singlePush, 8);

    uint64_t pawnsOnRank7 = pawns & RANK_7;
    uint64_t doublePush   = ((pawnsOnRank7 << 8) & empty) << 8 & empty;
    addPawnMoves(pawnsOnRank7, doublePush, 16);

    uint64_t captureLeft = (pawns << 7) & opponentPieces & NOT_FILE_H;
    addPawnMoves(pawns, captureLeft, 7);

    uint64_t captureRight = (pawns << 9) & opponentPieces & NOT_FILE_A;
    addPawnMoves(pawns, captureRight, 9);
  } else {
    uint64_t singlePush = (pawns >> 8) & empty;
    addPawnMoves(pawns, singlePush, -8);

    uint64_t pawnsOnRank2 = pawns & RANK_2;
    uint64_t doublePush   = ((pawnsOnRank2 >> 8) & empty) >> 8 & empty;
    addPawnMoves(pawnsOnRank2, doublePush, -16);

    uint64_t captureLeft = (pawns >> 9) & opponentPieces & NOT_FILE_H;
    addPawnMoves(pawns, captureLeft, -9);

    uint64_t captureRight = (pawns >> 7) & opponentPieces & NOT_FILE_A;
    addPawnMoves(pawns, captureRight, -7);
  }
}

void Board::generateKnightMoves() {
  static const int knightDx[8]    = {1, 2, 2, 1, -1, -2, -2, -1};
  static const int knightDy[8]    = {2, 1, -1, -2, -2, -1, 1, 2};
  uint64_t         knights        = (m_turn == PieceColor::White) ? m_white_knights : m_black_knights;
  uint64_t         ownPieces      = (m_turn == PieceColor::White) ? m_white_pieces : m_black_pieces;
  uint64_t         opponentPieces = (m_turn == PieceColor::White) ? m_black_pieces : m_white_pieces;

  while(knights) {
    int fromSquare = __builtin_ctzll(knights);
    knights &= knights - 1;
    uint64_t targets = m_knight_moves[fromSquare] & ~ownPieces;
    while(targets) {
      int toSquare = __builtin_ctzll(targets);
      targets &= targets - 1;
      m_moves.push_back(Move{static_cast<uint8_t>(fromSquare), static_cast<uint8_t>(toSquare)});
    }
  }
}

void Board::addPawnMoves(uint64_t fromBits, uint64_t toBits, int shift) {
  uint64_t moves = toBits;
  while(moves) {
    int toIndex   = __builtin_ctzll(moves);
    int fromIndex = toIndex - shift;
    if(shift < 0)
      fromIndex = toIndex - shift;
    m_moves.push_back(Move{(uint8_t)fromIndex, (uint8_t)toIndex});
    moves &= moves - 1;
  }
}