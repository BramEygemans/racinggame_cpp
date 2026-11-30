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
