#ifndef VEHICLETYPES_H
#define VEHICLETYPES_H

#include "CarItem.h"
// Vereiste 4: useful and correct inheritance
// SportsCar, RallyCar en FormulaCar erven van CarItem.
// Hierdoor delen ze dezelfde basisfunctionaliteit, maar kunnen ze
// hun eigen acceleratie, remkracht, topsnelheid en stuurkracht bepalen.
class SportsCar : public CarItem
{
public:
    SportsCar();

    QString carName() const override;
    double acceleration() const override;
    double brakeForce() const override;
    double reverseAcceleration() const override;
    double maximumSpeed() const override;
    double maximumReverseSpeed() const override;
    double steeringStrength() const override;
};

class RallyCar : public CarItem
{
public:
    RallyCar();

    QString carName() const override;
    double acceleration() const override;
    double brakeForce() const override;
    double reverseAcceleration() const override;
    double maximumSpeed() const override;
    double maximumReverseSpeed() const override;
    double steeringStrength() const override;
};

class FormulaCar : public CarItem
{
public:
    FormulaCar();

    QString carName() const override;
    double acceleration() const override;
    double brakeForce() const override;
    double reverseAcceleration() const override;
    double maximumSpeed() const override;
    double maximumReverseSpeed() const override;
    double steeringStrength() const override;
};

#endif // VEHICLETYPES_H
