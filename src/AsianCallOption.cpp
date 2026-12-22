#include "AsianCallOption.h"
#include <algorithm>

// Constructeur : on donne les dates a AsianOption et on stocke le strike.
AsianCallOption::AsianCallOption(const std::vector<double>& time_steps, double strike)
    : AsianOption(time_steps), _strike(strike)
{
}

// Payoff du call : z - K si z >= K, sinon 0.
double AsianCallOption::payoff(double z) const
{
    return std::max(0.0, z - _strike);
}
