#include "AsianCallOption.h"
#include <algorithm>

AsianCallOption::AsianCallOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
}

double AsianCallOption::payoff(double z) const
{
    return std::max(0.0, z - _strike);
}
