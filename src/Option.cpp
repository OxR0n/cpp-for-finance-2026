#include "Option.h"
#include <stdexcept>

// Constructeur : on initialise _expiry avec l'argument.
Option::Option(double expiry) : _expiry(expiry)
{
}

// Destructeur : rien a liberer, on garde celui par defaut.
Option::~Option() = default;

// Getter de l'echeance.
double Option::getExpiry() const
{
    return _expiry;
}

// Version par defaut (option europeenne) : seul le dernier prix du chemin compte,
// donc on renvoie h(S_tm) en appelant payoff() sur le dernier element.
// Si le chemin est vide, on leve une exception.
double Option::payoffPath(std::vector<double> path) const
{
    if (path.empty())
    {
        throw std::invalid_argument("Le chemin doit contenir au moins un prix.");
    }
    return payoff(path.back());
}

// Par defaut une option n'est pas asiatique (redefini dans AsianOption).
bool Option::isAsianOption() const
{
    return false;
}

// Par defaut une option n'est pas americaine (redefini dans AmericanOption).
bool Option::isAmericanOption() const
{
    return false;
}
