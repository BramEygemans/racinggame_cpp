<<<<<<< HEAD
#include "GameView.h"
#include "CarItem.h"
#include "VehicleTypes.h"

#include <QBrush>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QPen>
#include <QTimer>
#include <QString>

namespace
{
QString formatTime(qint64 milliseconds)
{
    const qint64 minutes = milliseconds / 60000;
    const qint64 seconds = (milliseconds / 1000) % 60;
    const qint64 tenths = (milliseconds % 1000) / 100;

    return QString("%1:%2.%3")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'))
        .arg(tenths);
}
}

GameView::GameView(QWidget *parent)
    : QGraphicsView(parent),
    m_timer(new QTimer(this)),
    m_playerCar(nullptr),
    m_hudText(nullptr),
    m_lapCount(0)
{
    auto *gameScene = new QGraphicsScene(this);
    gameScene->setSceneRect(0, 0, 960, 680);
    gameScene->setBackgroundBrush(QColor(55, 135, 65));
    setScene(gameScene);

    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(980, 700);
    setFocusPolicy(Qt::StrongFocus);

    auto *outerTrack = gameScene->addEllipse(
        130, 70, 700, 530,
        QPen(QColor(35, 35, 35), 5),
        QBrush(QColor(75, 75, 75))
        );

    auto *innerGrass = gameScene->addEllipse(
        300, 190, 360, 290,
        QPen(QColor(35, 35, 35), 5),
        QBrush(QColor(55, 135, 65))
        );

    outerTrack->setZValue(0);
    innerGrass->setZValue(1);

    // De rijzone is de buitenste ovaal min het gras in het midden.
    QPainterPath outerSafeArea;
    outerSafeArea.addEllipse(150, 90, 660, 490);

    QPainterPath innerSafeArea;
    innerSafeArea.addEllipse(280, 170, 400, 330);

    m_driveableArea = outerSafeArea.subtracted(innerSafeArea);

    for (int i = 0; i < 8; ++i) {
        const QColor tileColor = (i % 2 == 0) ? Qt::white : Qt::black;
        auto *tile = gameScene->addRect(
            476, 100 + i * 8, 8, 8,
            QPen(Qt::NoPen), QBrush(tileColor)
            );
        tile->setZValue(2);
    }

    m_hudText = gameScene->addText("");
    m_hudText->setDefaultTextColor(Qt::white);
    m_hudText->setPos(15, 15);
    m_hudText->setZValue(5);

    auto *instructions = gameScene->addText(
        "W / pijl omhoog: gas\n"
        "S / pijl omlaag: rem/achteruit\n"
        "A/D of pijlen: sturen\n"
        "1: SportsCar   2: RallyCar   3: FormulaCar"
        );
    instructions->setDefaultTextColor(Qt::white);
    instructions->setPos(15, 105);
    instructions->setZValue(5);

    m_playerCar = new SportsCar();
    m_playerCar->setZValue(4);
    gameScene->addItem(m_playerCar);

    m_previousPosition = m_playerCar->pos();

    m_raceClock.start();
    m_lapClock.start();
    updateHud();

    connect(m_timer, &QTimer::timeout, this, &GameView::gameLoop);
    m_timer->start(16);
}

void GameView::keyPressEvent(QKeyEvent *event)
{
    if (!event->isAutoRepeat()) {
        m_pressedKeys.insert(event->key());

        if (event->key() == Qt::Key_1)
            selectCar(1);
        else if (event->key() == Qt::Key_2)
            selectCar(2);
        else if (event->key() == Qt::Key_3)
            selectCar(3);
    }

    QGraphicsView::keyPressEvent(event);
}

void GameView::keyReleaseEvent(QKeyEvent *event)
{
    if (!event->isAutoRepeat())
        m_pressedKeys.remove(event->key());

    QGraphicsView::keyReleaseEvent(event);
}

void GameView::selectCar(int carNumber)
{
    const QPointF oldPosition = m_playerCar->pos();
    const qreal oldRotation = m_playerCar->rotation();

    scene()->removeItem(m_playerCar);
    delete m_playerCar;

    if (carNumber == 1)
        m_playerCar = new SportsCar();
    else if (carNumber == 2)
        m_playerCar = new RallyCar();
    else
        m_playerCar = new FormulaCar();

    m_playerCar->setPos(oldPosition);
    m_playerCar->setRotation(oldRotation);
    m_playerCar->setZValue(4);
    scene()->addItem(m_playerCar);

    m_previousPosition = m_playerCar->pos();
    updateHud();
}

void GameView::gameLoop()
{
    const bool accelerate =
        m_pressedKeys.contains(Qt::Key_W) ||
        m_pressedKeys.contains(Qt::Key_Up);

    const bool brake =
        m_pressedKeys.contains(Qt::Key_S) ||
        m_pressedKeys.contains(Qt::Key_Down);

    const bool left =
        m_pressedKeys.contains(Qt::Key_A) ||
        m_pressedKeys.contains(Qt::Key_Left);

    const bool right =
        m_pressedKeys.contains(Qt::Key_D) ||
        m_pressedKeys.contains(Qt::Key_Right);

    m_playerCar->setControls(accelerate, brake, left, right);
    m_playerCar->updatePhysics(m_driveableArea);

    const QPointF currentPosition = m_playerCar->pos();

    if (crossedFinishLine(m_previousPosition, currentPosition)) {
        ++m_lapCount;
        m_lapClock.restart();
    }

    m_previousPosition = currentPosition;
    updateHud();
}

bool GameView::crossedFinishLine(const QPointF &previousPosition,
                                 const QPointF &currentPosition) const
{
    constexpr qreal finishLineX = 480.0;
    constexpr qreal minimumY = 95.0;
    constexpr qreal maximumY = 165.0;

    const bool crossedFromLeftToRight =
        previousPosition.x() < finishLineX &&
        currentPosition.x() >= finishLineX;

    const bool stayedOnTopStraight =
        previousPosition.y() >= minimumY &&
        previousPosition.y() <= maximumY &&
        currentPosition.y() >= minimumY &&
        currentPosition.y() <= maximumY;

    return crossedFromLeftToRight && stayedOnTopStraight;
}

void GameView::updateHud()
{
    if (m_hudText == nullptr)
        return;

    const QString hud =
        QString("Auto: %1\nRonde: %2\nRacetijd: %3\nHuidige ronde: %4")
            .arg(m_playerCar->carName())
            .arg(m_lapCount)
            .arg(formatTime(m_raceClock.elapsed()))
            .arg(formatTime(m_lapClock.elapsed()));

    m_hudText->setPlainText(hud);
}
=======
#include "GameView.h"
#include "CarItem.h"

#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QTimer>
#include <QBrush>
#include <QPen>

GameView::GameView(QWidget *parent)
    : QGraphicsView(parent),
    m_timer(new QTimer(this)),
    m_playerCar(nullptr)
{
    auto *gameScene = new QGraphicsScene(this);
    gameScene->setSceneRect(0, 0, 960, 680);
    gameScene->setBackgroundBrush(QColor(55, 135, 65));
    setScene(gameScene);

    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(980, 700);
    setFocusPolicy(Qt::StrongFocus);

    // Buitenrand van het circuit.
    auto *outerTrack = gameScene->addEllipse(
        130, 70, 700, 530,
        QPen(QColor(35, 35, 35), 5),
        QBrush(QColor(75, 75, 75))
        );

    // Gras in het midden van het circuit.
    auto *innerGrass = gameScene->addEllipse(
        300, 190, 360, 290,
        QPen(QColor(35, 35, 35), 5),
        QBrush(QColor(55, 135, 65))
        );

    outerTrack->setZValue(0);
    innerGrass->setZValue(1);

    // Start-/finishlijn.
    for (int i = 0; i < 8; ++i) {
        const QColor tileColor = (i % 2 == 0) ? Qt::white : Qt::black;
        auto *tile = gameScene->addRect(
            490 + (i % 2) * 8, 70 + (i / 2) * 8,
            8, 8, QPen(Qt::NoPen), QBrush(tileColor)
            );
        tile->setZValue(2);
    }

    auto *instructions = gameScene->addText(
        "RACING GAME\nW / pijl omhoog: gas\nS / pijl omlaag: rem/achteruit\nA/D of pijlen: sturen"
        );
    instructions->setDefaultTextColor(Qt::white);
    instructions->setPos(15, 15);
    instructions->setZValue(3);

    m_playerCar = new CarItem();
    m_playerCar->setZValue(4);
    gameScene->addItem(m_playerCar);

    connect(m_timer, &QTimer::timeout, this, &GameView::gameLoop);
    m_timer->start(16); // Ongeveer 60 updates per seconde.
}

void GameView::keyPressEvent(QKeyEvent *event)
{
    if (!event->isAutoRepeat())
        m_pressedKeys.insert(event->key());

    QGraphicsView::keyPressEvent(event);
}

void GameView::keyReleaseEvent(QKeyEvent *event)
{
    if (!event->isAutoRepeat())
        m_pressedKeys.remove(event->key());

    QGraphicsView::keyReleaseEvent(event);
}

void GameView::gameLoop()
{
    const bool accelerate =
        m_pressedKeys.contains(Qt::Key_W) ||
        m_pressedKeys.contains(Qt::Key_Up);

    const bool brake =
        m_pressedKeys.contains(Qt::Key_S) ||
        m_pressedKeys.contains(Qt::Key_Down);

    const bool left =
        m_pressedKeys.contains(Qt::Key_A) ||
        m_pressedKeys.contains(Qt::Key_Left);

    const bool right =
        m_pressedKeys.contains(Qt::Key_D) ||
        m_pressedKeys.contains(Qt::Key_Right);

    m_playerCar->setControls(accelerate, brake, left, right);
    m_playerCar->updatePhysics();
}
>>>>>>> 4cbbe190c5b4b669096a8def83975e1a7181c9d2
