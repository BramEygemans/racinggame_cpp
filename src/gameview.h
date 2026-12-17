
#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QPainterPath>
#include <QSet>

#include "Leaderboard.h"

class QGraphicsTextItem;
class QKeyEvent;
class QTimer;
class CarItem;

class GameView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GameView(QWidget *parent = nullptr);

    const Leaderboard& getLeaderboard() const;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    void gameLoop();
    void updateHud();
    void selectCar(int carNumber);

    bool crossedFinishLine(const QPointF &previousPosition,
                           const QPointF &currentPosition) const;

    static constexpr int MAX_LAPS = 3;

    QTimer *m_timer;
    CarItem *m_playerCar;
    QGraphicsTextItem *m_hudText;
    QSet<int> m_pressedKeys;

    QPainterPath m_driveableArea;
    QPointF m_previousPosition;

    int m_lapCount;
    bool m_raceFinished;

    qint64 m_bestLapTime;

    QElapsedTimer m_raceClock;
    QElapsedTimer m_lapClock;

    Leaderboard m_leaderboard;
};

#endif // GAMEVIEW_H
