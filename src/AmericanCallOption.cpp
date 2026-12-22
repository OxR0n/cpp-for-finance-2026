#include "AmericanCallOption.h"
#include <algorithm>

// Constructeur : on donne l'echeance a AmericanOption et on stocke le strike.
AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

// Payoff du call : z - K si z >= K, sinon 0.
double AmericanCallOption::payoff(double z) const
{
    return std::max(0.0, z - _strike);
}
