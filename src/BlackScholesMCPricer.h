#ifndef BLACKSCHOLESMCPRICER_H
#define BLACKSCHOLESMCPRICER_H

#include "Option.h"
#include <vector>

// Pricer Monte Carlo sous la dynamique de Black-Scholes.
class BlackScholesMCPricer
{
private:
    struct TimeStep
    {
        double drift;
        double diffusion;
    };

    Option* _option; // Pointeur non proprietaire, l'option doit rester vivante pendant l'utilisation du pricer.
    double _initial_price;
    double _discount_factor;
    TimeStep _terminal_step{};
    std::vector<TimeStep> _time_steps; // dates d'observation des options asiatiques
    int _nb_paths = 0;
    double _mean_payoff = 0.0;
    double _payoff_m2 = 0.0;

public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    int getNbPaths() const;

    // Ajoute les nouveaux chemins aux estimations des appels precedents.
    void generate(int nb_paths);
    double operator()() const;
    // Bornes inferieure et superieure de l'intervalle de confiance a 95 %.
    std::vector<double> confidenceInterval() const;
};

#endif
