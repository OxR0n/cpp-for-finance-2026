#include "AsianCallOption.h"

AsianCallOption::AsianCallOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
}

double AsianCallOption::payoff(double z) const
{
    if (z >= _strike)
    {
        return z - _strike;
    }
    return 0.0;
}