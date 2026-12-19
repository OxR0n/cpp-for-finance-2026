#include "EuropeanDigitalPutOption.h"

double EuropeanDigitalPutOption::payoff(double z) const
{
    return z <= getStrike() ? 1.0 : 0.0;
}
