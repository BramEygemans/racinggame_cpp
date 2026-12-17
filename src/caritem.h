#ifndef CARITEM_H
#define CARITEM_H

#include <QColor>
#include <QGraphicsPolygonItem>
#include <QPainterPath>
#include <QPolygonF>
#include <QString>

// Vereiste 2: useful and correct abstraction
// CarItem bundelt de gemeenschappelijke functionaliteit van alle auto's.
// De specifieke eigenschappen zoals acceleratie en topsnelheid worden
// overgelaten aan de afgeleide klassen.

// Vereiste 7: useful and correct base class
// CarItem is de basisklasse voor alle voertuigen in het spel.
// Gemeenschappelijke functionaliteit zoals beweging, snelheid,
// stuurhoek en botsingsdetectie wordt hier geïmplementeerd.
// Hierdoor vermijden we dubbele code in de verschillende autoklassen.
class CarItem : public QGraphicsPolygonItem
{
public:
    explicit CarItem(const QColor &color, QGraphicsItem *parent = nullptr);
    virtual ~CarItem() = default;

    void setControls(bool accelerate, bool brake, bool turnLeft, bool turnRight);
    void updatePhysics(const QPainterPath &driveableArea);
// Vereiste 8: useful and correct abstract base class
// CarItem is abstract omdat de functies voor de specifieke rij-eigenschappen
// niet algemeen ingevuld kunnen worden. Elke afgeleide autoklasse moet
// deze functies implementeren. Hierdoor kan er geen onvolledig
// CarItem-object aangemaakt worden.

// Vereiste 9: useful and correct virtual function
// De virtuele functies maken het mogelijk dat CarItem via een pointer
// de juiste implementatie van de afgeleide autoklasse gebruikt.
// Zo krijgt bijvoorbeeld een RallyCar zijn eigen acceleratie en
// topsnelheid wanneer deze functies via een CarItem-pointer worden aangeroepen.
    virtual QString carName() const = 0;
    virtual double acceleration() const = 0;
    virtual double brakeForce() const = 0;
    virtual double reverseAcceleration() const = 0;
    virtual double maximumSpeed() const = 0;
    virtual double maximumReverseSpeed() const = 0;
    virtual double steeringStrength() const = 0;

// Vereiste 3: useful and correct encapsulation
// De interne toestand van de auto, zoals snelheid en stuurhoek,
// wordt afgeschermd met private variabelen. Hierdoor kan deze toestand
// niet rechtstreeks van buiten de klasse aangepast worden.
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
