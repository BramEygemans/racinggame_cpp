<<<<<<< HEAD
#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QPainterPath>
#include <QSet>

class QGraphicsTextItem;
class QKeyEvent;
class QTimer;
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
    void updateHud();
    void selectCar(int carNumber);
    bool crossedFinishLine(const QPointF &previousPosition,
                           const QPointF &currentPosition) const;

    QTimer *m_timer;
    CarItem *m_playerCar;
    QGraphicsTextItem *m_hudText;
    QSet<int> m_pressedKeys;

    QPainterPath m_driveableArea;
    QPointF m_previousPosition;

    int m_lapCount;
    QElapsedTimer m_raceClock;
    QElapsedTimer m_lapClock;
};

#endif // GAMEVIEW_H
=======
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
>>>>>>> 4cbbe190c5b4b669096a8def83975e1a7181c9d2
