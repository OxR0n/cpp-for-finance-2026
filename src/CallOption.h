#ifndef CALLOPTION_H
#define CALLOPTION_H

#include "EuropeanVanillaOption.h"

// Call europeen : droit d'acheter le sous-jacent au prix K a la date T.
class CallOption : public EuropeanVanillaOption
{
public:
    // On reutilise directement le constructeur de EuropeanVanillaOption.
    using EuropeanVanillaOption::EuropeanVanillaOption;

    // Payoff du call : max(z - K, 0).
    double payoff(double z) const override;
    // Un CallOption est toujours de type call.
    optionType GetOptionType() const override { return optionType::call; }
};

#endif
