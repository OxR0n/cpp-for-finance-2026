#include "PutOption.h"

double PutOption::payoff(double z) const
{
    // h(z) = K - z si K >= z, 0 sinon.
    if (getStrike() >= z)
    {
        return getStrike() - z;
    }
    return 0.0;
}

EuropeanVanillaOption::optionType PutOption::GetOptionType() const
{
    return optionType::put;
}