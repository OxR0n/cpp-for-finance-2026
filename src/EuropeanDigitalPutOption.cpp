#include "EuropeanDigitalPutOption.h"

double EuropeanDigitalPutOption::payoff(double z) const
{
    // h(z) = 1 si z <= K, 0 sinon.
    if (z <= getStrike())
    {
        return 1.0;
    }
    return 0.0;
}

EuropeanDigitalOption::optionType EuropeanDigitalPutOption::GetOptionType() const
{
    return optionType::put;
}