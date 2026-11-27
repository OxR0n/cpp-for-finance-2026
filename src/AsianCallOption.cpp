#include "AsianCallOption.h"
#include <stdexcept>

AsianCallOption::AsianCallOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
    // Les dates sont deja verifiees dans AsianOption.
    if (strike < 0.0)
    {
        throw std::invalid_argument("Le strike doit etre positif.");
    }
}

double AsianCallOption::payoff(double z) const
{
    if (z >= _strike)
    {
        return z - _strike;
    }
    return 0.0;
}