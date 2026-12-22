#include "PutOption.h"
#include <algorithm>

// Payoff du put : si K >= z on gagne K - z, sinon 0.
// std::max(0, K - z) donne exactement ce resultat.
double PutOption::payoff(double z) const
{
    return std::max(0.0, getStrike() - z);
}
