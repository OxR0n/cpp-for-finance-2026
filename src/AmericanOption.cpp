#include "AmericanOption.h"

// Une option americaine renvoie true (CRR s'en sert pour gerer l'exercice anticipe).
bool AmericanOption::isAmericanOption() const
{
    return true;
}
