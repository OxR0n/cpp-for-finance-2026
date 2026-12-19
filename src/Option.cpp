#include "Option.h"
#include <stdexcept>

Option::Option(double expiry) : _expiry(expiry)
{
}

Option::~Option() = default;

double Option::getExpiry() const
{
    return _expiry;
}

double Option::payoffPath(std::vector<double> path) const
{
    if (path.empty())
    {
        throw std::invalid_argument("Le chemin doit contenir au moins un prix.");
    }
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
