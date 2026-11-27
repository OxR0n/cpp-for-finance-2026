#include "AmericanCallOption.h"
#include <stdexcept>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
    // Meme verification que pour les options europeennes.
    if (strike < 0.0 || expiry < 0.0)
    {
        throw std::invalid_argument("Strike et expiry doivent etre positifs.");
    }
}

double AmericanCallOption::payoff(double z) const
{
    if (z >= _strike)
    {
        return z - _strike;
    }
    return 0.0;
}