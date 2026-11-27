#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

double AmericanPutOption::payoff(double z) const
{
    if (_strike >= z)
    {
        return _strike - z;
    }
    return 0.0;
}