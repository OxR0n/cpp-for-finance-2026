#ifndef ASIANCALLOPTION_H
#define ASIANCALLOPTION_H

#include "AsianOption.h"

class AsianCallOption : public AsianOption
{
private:
    double _strike;

public:
    AsianCallOption(const std::vector<double>& time_steps, double strike);

    double payoff(double z) const override;
};

#endif