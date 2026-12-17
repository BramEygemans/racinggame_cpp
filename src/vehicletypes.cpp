#include "VehicleTypes.h"

SportsCar::SportsCar()
    : CarItem(QColor(220, 45, 45))
{
}

QString SportsCar::carName() const { return "SportsCar"; }
double SportsCar::acceleration() const { return 0.12; }
double SportsCar::brakeForce() const { return 0.22; }
double SportsCar::reverseAcceleration() const { return 0.07; }
double SportsCar::maximumSpeed() const { return 5.0; }
double SportsCar::maximumReverseSpeed() const { return -2.0; }
double SportsCar::steeringStrength() const { return 2.8; }


RallyCar::RallyCar()
    : CarItem(QColor(45, 110, 220))
{
}

QString RallyCar::carName() const { return "RallyCar"; }
double RallyCar::acceleration() const { return 0.15; }
double RallyCar::brakeForce() const { return 0.24; }
double RallyCar::reverseAcceleration() const { return 0.08; }
double RallyCar::maximumSpeed() const { return 4.5; }
double RallyCar::maximumReverseSpeed() const { return -2.2; }
double RallyCar::steeringStrength() const { return 3.5; }


FormulaCar::FormulaCar()
    : CarItem(QColor(240, 195, 35))
{
}

QString FormulaCar::carName() const { return "FormulaCar"; }
double FormulaCar::acceleration() const { return 0.10; }
double FormulaCar::brakeForce() const { return 0.25; }
double FormulaCar::reverseAcceleration() const { return 0.06; }
double FormulaCar::maximumSpeed() const { return 6.5; }
double FormulaCar::maximumReverseSpeed() const { return -1.8; }
double FormulaCar::steeringStrength() const { return 2.3; }
