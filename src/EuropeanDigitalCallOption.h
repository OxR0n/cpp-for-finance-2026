#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H

#include "EuropeanDigitalOption.h"

// Call digital : paie 1 si le sous-jacent finit au-dessus du strike.
class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
public:
    // On reutilise directement le constructeur de EuropeanDigitalOption.
    using EuropeanDigitalOption::EuropeanDigitalOption;

    // Payoff : 1 si z >= K, 0 sinon.
    double payoff(double z) const override;
    // C'est toujours un call.
    optionType GetOptionType() const override { return optionType::call; }
};

#endif
