#include "AsianPutOption.h"
#include <algorithm>

// Constructeur : on donne les dates a AsianOption et on stocke le strike.
AsianPutOption::AsianPutOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
}

// Payoff du put : K - z si K >= z, sinon 0.
double AsianPutOption::payoff(double z) const
{
    return std::max(0.0, _strike - z);
}
