#ifndef CARITEM_H
#define CARITEM_H

#include <QColor>
#include <QGraphicsPolygonItem>
#include <QPainterPath>
#include <QPolygonF>
#include <QString>

class CarItem : public QGraphicsPolygonItem
{
public:
    explicit CarItem(const QColor &color, QGraphicsItem *parent = nullptr);
    virtual ~CarItem() = default;

    void setControls(bool accelerate, bool brake, bool turnLeft, bool turnRight);
    void updatePhysics(const QPainterPath &driveableArea);

    virtual QString carName() const = 0;
    virtual double acceleration() const = 0;
    virtual double brakeForce() const = 0;
    virtual double reverseAcceleration() const = 0;
    virtual double maximumSpeed() const = 0;
    virtual double maximumReverseSpeed() const = 0;
    virtual double steeringStrength() const = 0;

private:
    bool hitboxInsideTrack(const QPainterPath &driveableArea) const;

    double m_speed;
    double m_angle;
    bool m_accelerating;
    bool m_braking;
    bool m_turningLeft;
    bool m_turningRight;

    QPolygonF m_hitbox;
};

#endif // CARITEM_H
