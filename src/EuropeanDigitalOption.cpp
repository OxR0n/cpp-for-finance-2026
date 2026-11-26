#include "EuropeanDigitalOption.h"
#include <stdexcept>

EuropeanDigitalOption::EuropeanDigitalOption(double strike, double expiry)
    : Option(expiry), _strike(strike)
{
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Strike et expiry doivent etre positifs.");
    }
}

double EuropeanDigitalOption::getStrike() const
{
    return _strike;
}