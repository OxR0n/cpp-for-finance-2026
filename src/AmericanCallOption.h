#ifndef AMERICANCALLOPTION_H
#define AMERICANCALLOPTION_H

#include "AmericanOption.h"

class AmericanCallOption : public AmericanOption
{
private:
    double _strike;

public:
    AmericanCallOption(double strike, double expiry);

    double payoff(double z) const override;
};

#endif