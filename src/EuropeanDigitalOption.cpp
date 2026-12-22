#include "EuropeanDigitalOption.h"
#include <stdexcept>

// Constructeur : on passe l'echeance au constructeur de Option et on stocke le strike.
// Si l'echeance ou le strike est negatif, on leve une exception.
EuropeanDigitalOption::EuropeanDigitalOption(double expiry, double strike)
    : Option(expiry), _strike(strike)
{
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Le strike et l'echeance doivent etre positifs ou nuls.");
    }
}

// Getter du strike.
double EuropeanDigitalOption::getStrike() const
{
    return _strike;
}
