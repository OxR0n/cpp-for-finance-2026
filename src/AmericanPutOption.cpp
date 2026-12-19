#include "AmericanPutOption.h"
#include <algorithm>

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

double AmericanPutOption::payoff(double z) const
{
    return std::max(0.0, _strike - z);
}
