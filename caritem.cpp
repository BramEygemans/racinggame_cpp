#include "CarItem.h"

#include <QBrush>
#include <QPen>
#include <QPolygonF>
#include <QtMath>

CarItem::CarItem(QGraphicsItem *parent)
    : QGraphicsPolygonItem(parent),
    m_speed(0.0),
    m_angle(0.0),
    m_accelerating(false),
    m_braking(false),
    m_turningLeft(false),
    m_turningRight(false)
{
    // De voorkant van de auto wijst naar rechts.
    QPolygonF shape;
    shape << QPointF(24, 0)
          << QPointF(10, -10)
          << QPointF(-17, -10)
          << QPointF(-22, -6)
          << QPointF(-22, 6)
          << QPointF(-17, 10)
          << QPointF(10, 10);

    setPolygon(shape);
    setBrush(QColor(220, 45, 45));
    setPen(QPen(Qt::white, 2));
    setTransformOriginPoint(0, 0);
    setPos(500, 130);
}

void CarItem::setControls(bool accelerate, bool brake, bool turnLeft, bool turnRight)
{
    m_accelerating = accelerate;
    m_braking = brake;
    m_turningLeft = turnLeft;
    m_turningRight = turnRight;
}

void CarItem::updatePhysics()
{
    constexpr double acceleration = 0.13;
    constexpr double brakingForce = 0.18;
    constexpr double friction = 0.985;
    constexpr double maximumSpeed = 5.0;
    constexpr double reverseSpeed = -2.0;
    constexpr double steeringSpeed = 3.0;

    if (m_accelerating)
        m_speed += acceleration;

    if (m_braking)
        m_speed -= brakingForce;

    // Wrijving zorgt ervoor dat de auto vanzelf vertraagt.
    m_speed *= friction;

    if (m_speed > maximumSpeed)
        m_speed = maximumSpeed;

    if (m_speed < reverseSpeed)
        m_speed = reverseSpeed;

    // Sturen werkt sterker wanneer de auto beweegt.
    if (qAbs(m_speed) > 0.15) {
        const double direction = (m_speed >= 0.0) ? 1.0 : -1.0;

        if (m_turningLeft)
            m_angle -= steeringSpeed * direction;

        if (m_turningRight)
            m_angle += steeringSpeed * direction;
    }

    setRotation(m_angle);

    const double radians = qDegreesToRadians(m_angle);
    const double dx = qCos(radians) * m_speed;
    const double dy = qSin(radians) * m_speed;

    setPos(pos().x() + dx, pos().y() + dy);
}
