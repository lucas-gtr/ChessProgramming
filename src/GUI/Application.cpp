#include "GUI/Application.hpp"

#include "GUI/ChessWidget.hpp"

Application::Application(int& argc, char** argv) : QApplication(argc, argv), m_main_window(new QMainWindow) {

  m_main_window->setWindowTitle("Chess Application");
  m_main_window->resize(ChessWidget::BoardSize, ChessWidget::BoardSize + 50);
}

void Application::setChessWidget(ChessWidget* widget) {
  if(widget) {
    m_main_window->setCentralWidget(widget);
  } else {
    throw std::invalid_argument("ChessWidget cannot be null");
  }
}

int Application::run() {
  m_main_window->show();

  return exec();
}