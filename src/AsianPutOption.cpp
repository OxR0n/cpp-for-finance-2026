#include "AsianPutOption.h"

AsianPutOption::AsianPutOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
}

double AsianPutOption::payoff(double z) const
{
    if (_strike >= z)
    {
        return _strike - z;
    }
    return 0.0;
}