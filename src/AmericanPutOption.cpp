#include "AmericanPutOption.h"
#include <algorithm>

// Constructeur : on donne l'echeance a AmericanOption et on stocke le strike.
AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
}

// Payoff du put : K - z si K >= z, sinon 0.
double AmericanPutOption::payoff(double z) const
{
    return std::max(0.0, _strike - z);
}
