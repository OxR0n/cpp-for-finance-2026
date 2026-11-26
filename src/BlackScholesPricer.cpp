#include "BlackScholesPricer.h"
#include <cmath>

// Constante pi, necessaire pour la densite de la loi normale (delta digital).
const double PI = 3.14159265358979323846;

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(option), _asset_price(asset_price), _interest_rate(interest_rate),
      _volatility(volatility), _is_digital(false)
{
    _strike = option->_strike; // acces direct autorise : BlackScholesPricer est friend
    _is_call = (option->GetOptionType() == EuropeanVanillaOption::optionType::call);
}

BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(option), _asset_price(asset_price), _interest_rate(interest_rate),
      _volatility(volatility), _is_digital(true)
{
    _strike = option->_strike; // idem : friend
    _is_call = (option->GetOptionType() == EuropeanDigitalOption::optionType::call);
}

double BlackScholesPricer::normalCDF(double x) const
{
    // N(x) = 0.5 * erfc(-x / sqrt(2))
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double BlackScholesPricer::operator()() const
{
    double T = _option->getExpiry();
    double S = _asset_price;
    double K = _strike;
    double r = _interest_rate;
    double sigma = _volatility;

    double d1 = (std::log(S / K) + (r + sigma * sigma / 2.0) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);

    if (_is_digital)
    {
        if (_is_call)
        {
            return std::exp(-r * T) * normalCDF(d2);
        }
        return std::exp(-r * T) * normalCDF(-d2);
    }

    if (_is_call)
    {
        return S * normalCDF(d1) - K * std::exp(-r * T) * normalCDF(d2);
    }
    return K * std::exp(-r * T) * normalCDF(-d2) - S * normalCDF(-d1);
}

double BlackScholesPricer::delta() const
{
    double T = _option->getExpiry();
    double S = _asset_price;
    double K = _strike;
    double r = _interest_rate;
    double sigma = _volatility;

    double d1 = (std::log(S / K) + (r + sigma * sigma / 2.0) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);

    if (_is_digital)
    {
        // Densite de la loi normale centree reduite en d2.
        double densite = std::exp(-d2 * d2 / 2.0) / std::sqrt(2.0 * PI);
        double delta_digital = std::exp(-r * T) * densite / (S * sigma * std::sqrt(T));
        if (_is_call)
        {
            return delta_digital;
        }
        return -delta_digital;
    }

    if (_is_call)
    {
        return normalCDF(d1);
    }
    return normalCDF(d1) - 1.0;
}