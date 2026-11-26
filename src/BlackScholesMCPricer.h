#ifndef BLACKSCHOLESMCPRICER_H
#define BLACKSCHOLESMCPRICER_H

#include "Option.h"
#include <vector>

// Pricer Monte Carlo sous la dynamique de Black-Scholes.
class BlackScholesMCPricer
{
private:
    Option* _option; // pointeur non proprietaire
    double _initial_price;
    double _interest_rate;
    double _volatility;

    int _nb_paths;       // nombre de chemins deja generes
    double _sum;         // somme des payoffs actualises
    double _sum_sq;      // somme de leurs carres (pour l'intervalle de confiance)

    std::vector<double> _time_steps; // dates d'observation du chemin

public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    int getNbPaths() const;

    void generate(int nb_paths);
    double operator()() const;
    std::vector<double> confidenceInterval() const;
};

#endif