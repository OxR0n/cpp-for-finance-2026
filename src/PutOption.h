#ifndef PUTOPTION_H
#define PUTOPTION_H

#include "EuropeanVanillaOption.h"

class PutOption : public EuropeanVanillaOption
{
public:
    using EuropeanVanillaOption::EuropeanVanillaOption;

    double payoff(double z) const override;
    optionType GetOptionType() const override { return optionType::put; }
};

#endif

