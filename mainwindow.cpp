<<<<<<< HEAD
#include "MainWindow.h"
#include "GameView.h"

#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_gameView(new GameView(this))
{
    setWindowTitle("Racing Game");
    setCentralWidget(m_gameView);
    resize(1000, 760);

    statusBar()->showMessage(
        "W/pijl omhoog = gas | S/pijl omlaag = rem/achteruit | A/D of pijlen = sturen | 1-3 = auto kiezen"
        );
}
=======
#include "MainWindow.h"
#include "GameView.h"

#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_gameView(new GameView(this))
{
    setWindowTitle("Racing Game - Startproject");
    setCentralWidget(m_gameView);
    resize(1000, 760);

    statusBar()->showMessage(
        "Besturing: W / pijl omhoog = gas | S / pijl omlaag = rem/achteruit | A/D of pijlen = sturen"
        );
}
>>>>>>> 4cbbe190c5b4b669096a8def83975e1a7181c9d2
