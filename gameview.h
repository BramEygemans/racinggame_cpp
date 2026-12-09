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

    // Vereiste 6: useful and correct object composition
    // GameView beheert verschillende objecten die samen het racespel vormen.
    // De scene bevat de grafische onderdelen, de spelerauto stelt het voertuig
    // voor en de timer zorgt ervoor dat het spel regelmatig wordt bijgewerkt.
    // Hierdoor worden de onderdelen samengebracht in één klasse.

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
