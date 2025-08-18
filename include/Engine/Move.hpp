#ifndef ENGINE_MOVE_HPP
#define ENGINE_MOVE_HPP

#include <cstdint>
#include <stdexcept>

struct Move {
  uint8_t from = 0;
  uint8_t to   = 0;
};

#endif // ENGINE_MOVE_HPP