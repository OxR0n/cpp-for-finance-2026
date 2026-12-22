#include "EuropeanDigitalPutOption.h"

// Payoff du put digital : on renvoie 1 si z <= K, sinon 0.
double EuropeanDigitalPutOption::payoff(double z) const
{
    return z <= getStrike() ? 1.0 : 0.0;
}
