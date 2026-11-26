#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include "Option.h"

// Classe abstraite : option americaine (exercice possible a tout instant).
class AmericanOption : public Option
{
public:
    using Option::Option; // on reutilise le constructeur de Option

    bool isAmericanOption() const override;
};

#endif