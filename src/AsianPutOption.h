#ifndef ASIANPUTOPTION_H
#define ASIANPUTOPTION_H

#include "AsianOption.h"

class AsianPutOption : public AsianOption
{
private:
    double _strike;

public:
    AsianPutOption(const std::vector<double>& time_steps, double strike);

    double payoff(double z) const override;
};

#endif