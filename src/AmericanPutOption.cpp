#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double strike, double expiry)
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