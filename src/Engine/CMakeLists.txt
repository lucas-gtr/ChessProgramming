add_library(Engine STATIC
  Board.cpp
  FENParser.cpp
)

target_include_directories(Engine PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(Engine
    PUBLIC
)

