
#include "CarItem.h"

#include <QBrush>
#include <QPen>
#include <QtMath>

CarItem::CarItem(const QColor &color, QGraphicsItem *parent)
    : QGraphicsPolygonItem(parent),
    m_speed(0.0),
    m_angle(0.0),
    m_accelerating(false),
    m_braking(false),
    m_turningLeft(false),
    m_turningRight(false)
{
    QPolygonF carShape;

    carShape << QPointF(24, 0)
             << QPointF(10, -10)
             << QPointF(-17, -10)
             << QPointF(-22, -6)
             << QPointF(-22, 6)
             << QPointF(-17, 10)
             << QPointF(10, 10);

    setPolygon(carShape);
    setBrush(QBrush(color));
    setPen(QPen(Qt::white, 2));
    setTransformOriginPoint(0, 0);
    setPos(500, 130);

    // Hitbox kleiner dan de zichtbare auto.
    constexpr double hitboxScale = 0.72;

    for (const QPointF &point : carShape) {
        m_hitbox << QPointF(point.x() * hitboxScale,
                            point.y() * hitboxScale);
    }
}

void CarItem::setControls(bool accelerate, bool brake,
                          bool turnLeft, bool turnRight)
{
    m_accelerating = accelerate;
    m_braking = brake;
    m_turningLeft = turnLeft;
    m_turningRight = turnRight;
}

bool CarItem::hitboxInsideTrack(const QPainterPath &driveableArea) const
{
    const QPolygonF sceneHitbox = mapToScene(m_hitbox);

    for (const QPointF &point : sceneHitbox) {
        if (!driveableArea.contains(point))
            return false;
    }

    return driveableArea.contains(mapToScene(QPointF(0, 0)));
}

void CarItem::updatePhysics(const QPainterPath &driveableArea)
{
    constexpr double rollingResistance = 0.025;
    constexpr double grassSlowdown = 0.94;
    constexpr double maximumGrassSpeed = 1.8;

    if (m_accelerating)
        m_speed += acceleration();

    if (m_braking) {
        if (m_speed > 0.0)
            m_speed = qMax(0.0, m_speed - brakeForce());
        else
            m_speed -= reverseAcceleration();
    }

    if (!m_accelerating && !m_braking) {
        if (m_speed > 0.0)
            m_speed = qMax(0.0, m_speed - rollingResistance);
        else if (m_speed < 0.0)
            m_speed = qMin(0.0, m_speed + rollingResistance);
    }

    m_speed = qBound(maximumReverseSpeed(), m_speed, maximumSpeed());

    const double steeringFactor = qBound(0.0, qAbs(m_speed) / 2.5, 1.0);
    const double steeringAngle = steeringStrength() * steeringFactor;
    const double drivingDirection = (m_speed >= 0.0) ? 1.0 : -1.0;

    if (m_turningLeft)
        m_angle -= steeringAngle * drivingDirection;

    if (m_turningRight)
        m_angle += steeringAngle * drivingDirection;

    setRotation(m_angle);

    const double radians = qDegreesToRadians(m_angle);
    const double dx = qCos(radians) * m_speed;
    const double dy = qSin(radians) * m_speed;

    setPos(pos().x() + dx, pos().y() + dy);

    // Op gras vertraagt de auto, maar hij stopt niet onmiddellijk.
    if (!hitboxInsideTrack(driveableArea)) {
        m_speed *= grassSlowdown;

        if (m_speed > maximumGrassSpeed)
            m_speed = maximumGrassSpeed;
        else if (m_speed < -maximumGrassSpeed)
            m_speed = -maximumGrassSpeed;
    }
}
