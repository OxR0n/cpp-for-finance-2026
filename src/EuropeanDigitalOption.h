#ifndef EUROPEANDIGITALOPTION_H
#define EUROPEANDIGITALOPTION_H

#include "Option.h"

// Classe abstraite : option digitale europeenne (paie 1 ou 0).
// Meme organisation que EuropeanVanillaOption.
class EuropeanDigitalOption : public Option
{
private:
    double _strike; // prix d'exercice K

    // BlackScholesPricer est une classe amie : elle peut lire _strike directement.
    friend class BlackScholesPricer;

protected:
    // Renvoie le strike, accessible seulement aux classes filles.
    double getStrike() const;

public:
    // Type de l'option : call ou put.
    enum class optionType { call, put };

    // Constructeur : appelle celui de Option et verifie que T et K sont >= 0.
    EuropeanDigitalOption(double expiry, double strike);

    // Renvoie call ou put. Pure virtuelle : definie dans les classes filles.
    virtual optionType GetOptionType() const = 0;
};

#endif
