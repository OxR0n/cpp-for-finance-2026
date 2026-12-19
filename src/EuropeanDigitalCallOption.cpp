#include "EuropeanDigitalCallOption.h"

double EuropeanDigitalCallOption::payoff(double z) const
{
    return z >= getStrike() ? 1.0 : 0.0;
}
