#include "EuropeanVanillaOption.h"
#include <stdexcept>

EuropeanVanillaOption::EuropeanVanillaOption(double expiry, double strike)
    : Option(expiry), _strike(strike) // on appelle le constructeur de la classe mere
{
    // Consigne : les arguments doivent etre non negatifs.
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Strike et expiry doivent etre positifs.");
    }
}

double EuropeanVanillaOption::getStrike() const
{
    return _strike;
}