#ifndef EUROPEANDIGITALPUTOPTION_H
#define EUROPEANDIGITALPUTOPTION_H

#include "EuropeanDigitalOption.h"

// Put digital : paie 1 si le sous-jacent finit en dessous du strike.
class EuropeanDigitalPutOption : public EuropeanDigitalOption
{
public:
    // On reutilise directement le constructeur de EuropeanDigitalOption.
    using EuropeanDigitalOption::EuropeanDigitalOption;

    // Payoff : 1 si z <= K, 0 sinon.
    double payoff(double z) const override;
    // C'est toujours un put.
    optionType GetOptionType() const override { return optionType::put; }
};

#endif
