#ifndef EUROPEANDIGITALCALLOPTION_H
#define EUROPEANDIGITALCALLOPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
public:
    using EuropeanDigitalOption::EuropeanDigitalOption;

    double payoff(double z) const override;
    optionType GetOptionType() const override { return optionType::call; }
};

#endif
