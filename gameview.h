#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include <QGraphicsView>
#include <QSet>

class QTimer;
class QKeyEvent;
class CarItem;

class GameView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GameView(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    void gameLoop();

    QTimer *m_timer;
    CarItem *m_playerCar;
    QSet<int> m_pressedKeys;
};

#endif // GAMEVIEW_H
