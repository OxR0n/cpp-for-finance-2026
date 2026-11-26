#include "Option.h"

Option::Option(double expiry) : _expiry(expiry)
{
}

Option::~Option()
{
    // Rien a liberer ici : pas d'allocation dynamique dans Option.
}

double Option::getExpiry() const
{
    return _expiry;
}

double Option::payoffPath(const std::vector<double>& path) const
{
    // Version non redefinie : on ne garde que le dernier prix du chemin.
    return payoff(path.back());
}

bool Option::isAsianOption() const
{
    return false;
}

bool Option::isAmericanOption() const
{
    return false;
}