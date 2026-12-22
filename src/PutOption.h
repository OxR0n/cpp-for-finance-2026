#ifndef PUTOPTION_H
#define PUTOPTION_H

#include "EuropeanVanillaOption.h"

// Put europeen : droit de vendre le sous-jacent au prix K a la date T.
class PutOption : public EuropeanVanillaOption
{
public:
    // On reutilise directement le constructeur de EuropeanVanillaOption.
    using EuropeanVanillaOption::EuropeanVanillaOption;

    // Payoff du put : max(K - z, 0).
    double payoff(double z) const override;
    // Un PutOption est toujours de type put.
    optionType GetOptionType() const override { return optionType::put; }
};

#endif
