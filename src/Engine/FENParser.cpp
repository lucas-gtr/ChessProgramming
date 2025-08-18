#include "Engine/FENParser.hpp"

#include <stdexcept>

namespace FEN {

Board parseFEN(const std::string_view& fen) {
  Board  board;
  size_t index  = 0;
  size_t square = 0;

  char c = fen[index];
  while(c != ' ' && square < 64) {
    if(isdigit(c)) {
      square += c - '0'; // Skip empty squares
    } else if(c == '/') {
      index++;
      c = fen[index];
      continue;
    } else {
      PieceType type;
      char      piece_char = tolower(c);

      switch(piece_char) {
      case 'p':
        type = PieceType::Pawn;
        break;
      case 'r':
        type = PieceType::Rook;
        break;
      case 'n':
        type = PieceType::Knight;
        break;
      case 'b':
        type = PieceType::Bishop;
        break;
      case 'q':
        type = PieceType::Queen;
        break;
      case 'k':
        type = PieceType::King;
        break;
      default:
        throw std::invalid_argument("Invalid piece character in FEN");
      }

      PieceColor color = (c >= 'a') ? PieceColor::Black : PieceColor::White;

      board.setPiece(square, type, color);
      square++;
    }
    index++;
    c = fen[index];
  }

  // Set turn
  index++;
  c = fen[index];
  if(c == 'w') {
    board.setTurn(PieceColor::White);
  } else if(c == 'b') {
    board.setTurn(PieceColor::Black);
  } else {
    throw std::invalid_argument("Invalid turn character in FEN");
  }

  // Set castling rights
  index += 2; // Skip space and next character
  bool white_king_side  = false;
  bool white_queen_side = false;
  bool black_king_side  = false;
  bool black_queen_side = false;
  while(fen[index] != ' ') {
    switch(fen[index]) {
    case 'K':
      white_king_side = true;
      break;
    case 'Q':
      white_queen_side = true;
      break;
    case 'k':
      black_king_side = true;
      break;
    case 'q':
      black_queen_side = true;
      break;
    case '-':
      break; // No castling rights
    default:
      throw std::invalid_argument("Invalid castling rights character in FEN");
    }
    index++;
  }
  board.setCastlingRights(white_king_side, white_queen_side, black_king_side, black_queen_side);

  // Set en passant square
  index++;
  c = fen[index];
  if(c != '-') {
    if(c < 'a' || c > 'h') {
      throw std::invalid_argument("Invalid en passant square in FEN");
    }
    uint8_t en_passant_square = static_cast<uint8_t>(c - 'a');
    index++;
    if(fen[index] < '1' || fen[index] > '8') {
      throw std::invalid_argument("Invalid en passant square in FEN");
    }
    en_passant_square += (fen[index] - '1') * 8;
    board.setEnPassant(en_passant_square);
  }

  // Set halfmove clock
  index += 2;
  uint8_t halfmove_clock = 0;
  while(fen[index] != ' ') {
    if(!isdigit(fen[index])) {
      throw std::invalid_argument("Invalid halfmove clock in FEN");
    }
    halfmove_clock = halfmove_clock * 10 + (fen[index] - '0');
    index++;
  }
  board.setHalfmoveClock(halfmove_clock);

  // Set fullmove number
  index++;
  uint8_t fullmove_number = 0;
  while(fen[index] != '\0' && fen[index] != '\n' && fen[index] != '\r' && fen[index] != ' ') {
    if(!isdigit(fen[index])) {
      throw std::invalid_argument("Invalid fullmove number in FEN");
    }
    fullmove_number = fullmove_number * 10 + (fen[index] - '0');
    index++;
  }

  return board;
}

std::string getFEN(const Board& board) {
  // This function is not implemented in this snippet.
  // It would convert the current state of the board back to a FEN string.
  throw std::runtime_error("getFEN function is not implemented yet.");
}
}; // namespace FEN