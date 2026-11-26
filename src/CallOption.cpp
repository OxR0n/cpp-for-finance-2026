#include "CallOption.h"

double CallOption::payoff(double z) const
{
    // h(z) = z - K si z >= K, 0 sinon.
    if (z >= getStrike())
    {
        return z - getStrike();
    }
    return 0.0;
}

EuropeanVanillaOption::optionType CallOption::GetOptionType() const
{
    return optionType::call;
}