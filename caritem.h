<<<<<<< HEAD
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
=======
#ifndef CARITEM_H
#define CARITEM_H

#include <QGraphicsPolygonItem>

class CarItem : public QGraphicsPolygonItem
{
public:
    explicit CarItem(QGraphicsItem *parent = nullptr);

    void setControls(bool accelerate, bool brake, bool turnLeft, bool turnRight);
    void updatePhysics();

private:
    double m_speed;
    double m_angle;
    bool m_accelerating;
    bool m_braking;
    bool m_turningLeft;
    bool m_turningRight;
};

#endif // CARITEM_H
>>>>>>> 4cbbe190c5b4b669096a8def83975e1a7181c9d2
