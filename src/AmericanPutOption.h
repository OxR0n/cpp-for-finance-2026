#ifndef AMERICANPUTOPTION_H
#define AMERICANPUTOPTION_H

#include "AmericanOption.h"

// Put americain : payoff max(K - z, 0), exercable a tout moment.
class AmericanPutOption : public AmericanOption
{
private:
    double _strike; // prix d'exercice K

public:
    // Constructeur : echeance + strike.
    AmericanPutOption(double expiry, double strike);

    // Payoff du put : max(K - z, 0).
    double payoff(double z) const override;
};

#endif
