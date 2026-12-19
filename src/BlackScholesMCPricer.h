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

    Option* _option; // pointeur non proprietaire
    double _initial_price;
    double _discount_factor;
    std::vector<TimeStep> _time_steps;
    int _nb_paths = 0;
    double _payoff_sum = 0.0;
    double _squared_payoff_sum = 0.0;

public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    int getNbPaths() const;

    void generate(int nb_paths);
    double operator()() const;
    std::vector<double> confidenceInterval() const;
};

#endif
