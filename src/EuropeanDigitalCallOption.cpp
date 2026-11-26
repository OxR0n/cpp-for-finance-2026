#include "EuropeanDigitalCallOption.h"

double EuropeanDigitalCallOption::payoff(double z) const
{
    // h(z) = 1 si z >= K, 0 sinon.
    if (z >= getStrike())
    {
        return 1.0;
    }
    return 0.0;
}

EuropeanDigitalOption::optionType EuropeanDigitalCallOption::GetOptionType() const
{
    return optionType::call;
}