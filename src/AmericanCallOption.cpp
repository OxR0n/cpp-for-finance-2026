#include "AmericanCallOption.h"
#include <algorithm>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

double AmericanCallOption::payoff(double z) const
{
    return std::max(0.0, z - _strike);
}
