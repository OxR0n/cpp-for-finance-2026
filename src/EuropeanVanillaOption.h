#ifndef EUROPEANVANILLAOPTION_H
#define EUROPEANVANILLAOPTION_H

#include "Option.h"

// Classe abstraite : option europeenne vanilla (call ou put).
class EuropeanVanillaOption : public Option
{
private:
    double _strike;

    // Le pricer Black-Scholes a besoin du strike : on lui donne l'amitie.
    friend class BlackScholesPricer;

protected:
    // Getter protected : les classes filles (CallOption, PutOption)
    // peuvent lire le strike sans le rendre public.
    double getStrike() const;

public:
    enum class optionType { call, put };

    EuropeanVanillaOption(double expiry, double strike);

    // Chaque classe fille dira si elle est un call ou un put.
    virtual optionType GetOptionType() const = 0;
};

#endif