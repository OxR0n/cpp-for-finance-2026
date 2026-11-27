#include "AsianPutOption.h"
#include <stdexcept>

AsianPutOption::AsianPutOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
    // Les dates sont deja verifiees dans AsianOption.
    if (strike < 0.0)
    {
        throw std::invalid_argument("Le strike doit etre positif.");
    }
}

double AsianPutOption::payoff(double z) const
{
    if (_strike >= z)
    {
        return _strike - z;
    }
    return 0.0;
}