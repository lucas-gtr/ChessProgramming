#ifndef GUI_APPLICATION_HPP
#define GUI_APPLICATION_HPP

#include <QApplication>
#include <QMainWindow>

class ChessWidget;

class Application : public QApplication {
public:
  Application(int& argc, char** argv);

  void setChessWidget(ChessWidget* widget);
  int  run();

private:
  QMainWindow* m_main_window;
};

#endif // GUI_APPLICATION_HPP