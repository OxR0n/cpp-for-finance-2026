#include "AmericanCallOption.h"

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

double AmericanCallOption::payoff(double z) const
{
    if (z >= _strike)
    {
        return z - _strike;
    }
    return 0.0;
}