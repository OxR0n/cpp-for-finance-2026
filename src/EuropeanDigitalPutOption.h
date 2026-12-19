#ifndef EUROPEANDIGITALPUTOPTION_H
#define EUROPEANDIGITALPUTOPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption
{
public:
    using EuropeanDigitalOption::EuropeanDigitalOption;

    double payoff(double z) const override;
    optionType GetOptionType() const override { return optionType::put; }
};

#endif
