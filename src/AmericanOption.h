#ifndef AMERICANOPTION_H
#define AMERICANOPTION_H

#include "Option.h"

// Classe abstraite : option americaine (on peut l'exercer a tout moment avant T).
class AmericanOption : public Option
{
public:
    // On reutilise directement le constructeur de Option.
    using Option::Option;

    // Une option americaine renvoie true.
    bool isAmericanOption() const override;
};

#endif
