#ifndef BLACKSCHOLESPRICER_H
#define BLACKSCHOLESPRICER_H

#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

// Pricer par formule fermee de Black-Scholes (options vanilla et digitales).
class BlackScholesPricer
{
private:
    Option* _option; // Pointeur non proprietaire : l'option doit rester vivante pendant l'utilisation du pricer.
    double _asset_price;   // S
    double _interest_rate; // r
    double _volatility;    // sigma
    double _strike;        // K (lu grace a l'amitie avec la classe de l'option)
    bool _is_call;         // true pour un call, false pour un put
    bool _is_digital;      // true pour une option digitale

    // Fonction de repartition de la loi normale N(x).
    double normalCDF(double x) const;
    // Calcule d1 de la formule de Black-Scholes.
    double computeD1(double expiry, double total_volatility) const;

public:
    // Constructeur pour une option vanilla.
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                       double interest_rate, double volatility);
    // Surcharge du constructeur pour une option digitale.
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                       double interest_rate, double volatility);

    // Renvoie le prix de l'option.
    double operator()() const;
    // Renvoie le delta de l'option (derivee du prix par rapport a S).
    double delta() const;
};

#endif
