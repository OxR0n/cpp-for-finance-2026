#include "CallOption.h"
#include <algorithm>

// Payoff du call : si z >= K on gagne z - K, sinon 0.
// std::max(0, z - K) donne exactement ce resultat.
double CallOption::payoff(double z) const
{
    return std::max(0.0, z - getStrike());
}
