#include "EuropeanDigitalCallOption.h"

// Payoff du call digital : on renvoie 1 si z >= K, sinon 0.
double EuropeanDigitalCallOption::payoff(double z) const
{
    return z >= getStrike() ? 1.0 : 0.0;
}
