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
