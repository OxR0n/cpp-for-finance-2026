#include "EuropeanDigitalOption.h"
#include <stdexcept>

EuropeanDigitalOption::EuropeanDigitalOption(double expiry, double strike)
    : Option(expiry), _strike(strike)
{
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Le strike et l'echeance doivent etre positifs ou nuls.");
    }
}

double EuropeanDigitalOption::getStrike() const
{
    return _strike;
}
