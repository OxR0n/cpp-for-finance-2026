#ifndef EUROPEANVANILLAOPTION_H
#define EUROPEANVANILLAOPTION_H

#include "Option.h"

// Classe abstraite : option europeenne vanilla (call ou put).
class EuropeanVanillaOption : public Option
{
private:
    double _strike; // prix d'exercice K

    // BlackScholesPricer est une classe amie : elle peut lire _strike directement.
    friend class BlackScholesPricer;

protected:
    // Renvoie le strike. Protected : seules les classes filles (call, put) y ont acces.
    double getStrike() const;

public:
    // Type de l'option : call ou put.
    enum class optionType { call, put };

    // Constructeur : appelle celui de Option et verifie que T et K sont >= 0.
    EuropeanVanillaOption(double expiry, double strike);

    // Renvoie call ou put. Pure virtuelle : definie dans CallOption et PutOption.
    virtual optionType GetOptionType() const = 0;
};

#endif
