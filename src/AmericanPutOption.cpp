#include "AmericanPutOption.h"
#include <stdexcept>

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
    // Meme verification que pour les options europeennes.
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Strike et expiry doivent etre positifs.");
    }
}

double AmericanPutOption::payoff(double z) const
{
    if (_strike >= z)
    {
        return _strike - z;
    }
    return 0.0;
}