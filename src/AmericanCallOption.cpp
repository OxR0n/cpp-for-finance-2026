#include "AmericanCallOption.h"

AmericanCallOption::AmericanCallOption(double strike, double expiry)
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