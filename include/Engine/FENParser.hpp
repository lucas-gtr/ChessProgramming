#ifndef ENGINE_FENPARSER_HPP
#define ENGINE_FENPARSER_HPP

#include <string_view>

#include "Engine/Board.hpp"

namespace FEN {

Board parseFEN(const std::string_view& fen);

std::string getFEN(const Board& board);

} // namespace FEN

#endif // ENGINE_FENPARSER_HPP