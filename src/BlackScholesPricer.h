#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H

#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

// Pricer par formule fermee de Black-Scholes (vanilla et digital).
class BlackScholesPricer
{
private:
    Option* _option; // Pointeur non proprietaire, l'option doit rester vivante pendant l'utilisation du pricer.
    double _asset_price;
    double _interest_rate;
    double _volatility;
    double _strike;
    bool _is_call;
    bool _is_digital;

    double normalCDF(double x) const;
    double computeD1(double expiry, double total_volatility) const;

public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                       double interest_rate, double volatility);
    // Surcharge pour les options digitales.
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                       double interest_rate, double volatility);

    double operator()() const; // prix
    double delta() const;      // delta
};

#endif
