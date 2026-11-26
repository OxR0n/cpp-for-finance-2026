#ifndef CALLOPTION_H
#define CALLOPTION_H

#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption
{
public:
    // On reutilise tel quel le constructeur de EuropeanVanillaOption.
    using EuropeanVanillaOption::EuropeanVanillaOption;

    double payoff(double z) const override;
    optionType GetOptionType() const override;
};

#endif