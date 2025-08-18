set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

add_library(QtGUI STATIC
    Application.cpp
    ChessWidget.cpp
    Square.cpp
)

target_include_directories(QtGUI PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${Qt6Widgets_INCLUDE_DIRS}
)

set(CMAKE_PREFIX_PATH ${Qt6Widgets_INCLUDE_DIRS})
find_package(Qt6 REQUIRED COMPONENTS Widgets SvgWidgets)

target_link_libraries(QtGUI
    PUBLIC
        Engine
        Qt6::Widgets
        Qt6::SvgWidgets
)

