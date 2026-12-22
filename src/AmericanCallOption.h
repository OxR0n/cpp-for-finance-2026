#ifndef AMERICANCALLOPTION_H
#define AMERICANCALLOPTION_H

#include "AmericanOption.h"

// Call americain : payoff max(z - K, 0), exercable a tout moment.
class AmericanCallOption : public AmericanOption
{
private:
    double _strike; // prix d'exercice K

public:
    // Constructeur : echeance + strike.
    AmericanCallOption(double expiry, double strike);

    // Payoff du call : max(z - K, 0).
    double payoff(double z) const override;
};

#endif
