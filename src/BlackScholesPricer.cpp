#include "BlackScholesPricer.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace
{
constexpr double pi = 3.14159265358979323846;
const double inv_sqrt_2 = 1.0 / std::sqrt(2.0);
const double inv_sqrt_2pi = 1.0 / std::sqrt(2.0 * pi);

// Fonction d'aide : leve une exception si on donne un pointeur nul au pricer.
Option* checkedOption(Option* option)
{
    if (option == nullptr)
    {
        throw std::invalid_argument("Le pricer Black-Scholes requiert une option.");
    }
    return option;
}
}

// Constructeur vanilla : on stocke les donnees de marche, on lit le strike
// (acces autorise car BlackScholesPricer est amie) et on retient si c'est un call ou un put.
BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(checkedOption(option)), _asset_price(asset_price), _interest_rate(interest_rate),
      _volatility(volatility), _strike(option->_strike),
      _is_call(option->GetOptionType() == EuropeanVanillaOption::optionType::call), _is_digital(false)
{
}

// Constructeur digital : meme chose, mais on note que l'option est digitale.
BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(checkedOption(option)), _asset_price(asset_price), _interest_rate(interest_rate),
      _volatility(volatility), _strike(option->_strike),
      _is_call(option->GetOptionType() == EuropeanDigitalOption::optionType::call), _is_digital(true)
{
}

// Loi normale : N(x) = 0.5 * erfc(-x / sqrt(2)) (indice du sujet : std::erfc).
double BlackScholesPricer::normalCDF(double x) const
{
    return 0.5 * std::erfc(-x * inv_sqrt_2);
}

// d1 = (ln(S / K) + (r + sigma^2 / 2) * T) / (sigma * sqrt(T)).
double BlackScholesPricer::computeD1(double expiry, double total_volatility) const
{
    const double drift = _interest_rate + _volatility * _volatility * 0.5;
    return (std::log(_asset_price / _strike) + drift * expiry) / total_volatility;
}

// Prix de Black-Scholes :
// - call vanilla   : S * N(d1) - K * exp(-rT) * N(d2)
// - put vanilla    : K * exp(-rT) * N(-d2) - S * N(-d1)
// - call digital   : exp(-rT) * N(d2)
// - put digital    : exp(-rT) * N(-d2)
// avec d2 = d1 - sigma * sqrt(T).
// Les cas limites (T = 0, S = 0, K = 0, sigma = 0) sont traites a part
// car la formule diviserait par zero ou prendrait le log de 0.
double BlackScholesPricer::operator()() const
{
    const double expiry = _option->getExpiry();
    // T = 0 : l'option vaut directement son payoff.
    if (expiry == 0.0)
    {
        return _option->payoff(_asset_price);
    }

    const double discount_factor = std::exp(-_interest_rate * expiry);
    const double discounted_strike = _strike * discount_factor;
    // Cas sans hasard : on compare S au strike actualise.
    if (_asset_price == 0.0 || _strike == 0.0 || _volatility == 0.0)
    {
        if (_is_digital)
        {
            const bool pays = _is_call ? _asset_price >= discounted_strike : _asset_price <= discounted_strike;
            return pays ? discount_factor : 0.0;
        }
        const double exercise_value = _is_call ? _asset_price - discounted_strike : discounted_strike - _asset_price;
        return std::max(exercise_value, 0.0);
    }

    const double total_volatility = _volatility * std::sqrt(expiry);
    const double d1 = computeD1(expiry, total_volatility);
    const double d2 = d1 - total_volatility;

    if (_is_digital)
    {
        return discount_factor * normalCDF(_is_call ? d2 : -d2);
    }

    if (_is_call)
    {
        return _asset_price * normalCDF(d1) - discounted_strike * normalCDF(d2);
    }
    return discounted_strike * normalCDF(-d2) - _asset_price * normalCDF(-d1);
}

// Delta de Black-Scholes :
// - call vanilla : N(d1)
// - put vanilla  : -N(-d1)  (= N(d1) - 1)
// - call digital : exp(-rT) * densite(d2) / (S * sigma * sqrt(T))
// - put digital  : l'oppose du delta du call digital
// Les cas limites sont traites a part comme pour le prix.
double BlackScholesPricer::delta() const
{
    // K = 0 : le call vanilla vaut S (delta 1), le call digital vaut toujours 1 (delta 0).
    if (_strike == 0.0 && (!_is_digital || _is_call))
    {
        return !_is_digital && _is_call ? 1.0 : 0.0;
    }

    const double expiry = _option->getExpiry();
    // Cas sans hasard : le delta vaut 0, 1 ou -1 selon que l'option est dans la monnaie ou non.
    if (expiry == 0.0 || _asset_price == 0.0 || _strike == 0.0 || _volatility == 0.0)
    {
        const double discounted_strike = _strike * std::exp(-_interest_rate * expiry);
        if (_asset_price == discounted_strike)
        {
            // Pile au strike, le prix n'est pas derivable : on renvoie NaN.
            return std::numeric_limits<double>::quiet_NaN();
        }
        if (_is_digital)
        {
            return 0.0;
        }
        if (_is_call)
        {
            return _asset_price > discounted_strike ? 1.0 : 0.0;
        }
        return _asset_price < discounted_strike ? -1.0 : 0.0;
    }

    const double total_volatility = _volatility * std::sqrt(expiry);
    const double d1 = computeD1(expiry, total_volatility);
    if (!_is_digital)
    {
        return _is_call ? normalCDF(d1) : -normalCDF(-d1);
    }

    const double d2 = d1 - total_volatility;
    const double density = std::exp(-d2 * d2 * 0.5) * inv_sqrt_2pi;
    const double digital_delta = std::exp(-_interest_rate * expiry) * density / (_asset_price * total_volatility);
    return _is_call ? digital_delta : -digital_delta;
}
