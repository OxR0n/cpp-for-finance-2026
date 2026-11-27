#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H

#include "Option.h"

// Meme architecture que EuropeanVanillaOption, mais payoff binaire.
class EuropeanDigitalOption : public Option
{
private:
    double _strike;

    friend class BlackScholesPricer;

protected:
    double getStrike() const;

public:
    enum class optionType { call, put };

    EuropeanDigitalOption(double expiry, double strike);

    virtual optionType GetOptionType() const = 0;
};

#endif