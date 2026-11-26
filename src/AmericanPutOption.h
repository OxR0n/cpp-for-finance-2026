#ifndef AMERICANPUTOPTION_H
#define AMERICANPUTOPTION_H

#include "AmericanOption.h"

class AmericanPutOption : public AmericanOption
{
private:
    double _strike;

public:
    AmericanPutOption(double strike, double expiry);

    double payoff(double z) const override;
};

#endif