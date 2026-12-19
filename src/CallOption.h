#ifndef CALLOPTION_H
#define CALLOPTION_H

#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption
{
public:
    using EuropeanVanillaOption::EuropeanVanillaOption;

    double payoff(double z) const override;
    optionType GetOptionType() const override { return optionType::call; }
};

#endif
