#ifndef BLACKSCHOLESMCPRICER_H
#define BLACKSCHOLESMCPRICER_H

#include "Option.h"
#include <vector>

// Pricer Monte Carlo sous la dynamique de Black-Scholes.
class BlackScholesMCPricer
{
private:
    // Coefficients d'un pas de temps : S_tk = S_tk-1 * exp(drift + diffusion * Z).
    struct TimeStep
    {
        double drift;     // (r - sigma^2 / 2) * (tk - tk-1)
        double diffusion; // sigma * sqrt(tk - tk-1)
    };

    Option* _option; // Pointeur non proprietaire : l'option doit rester vivante pendant l'utilisation du pricer.
    double _initial_price;             // S0
    double _discount_factor;           // exp(-rT)
    TimeStep _terminal_step{};         // pas unique de 0 a T (options europeennes)
    std::vector<TimeStep> _time_steps; // un pas par date d'observation (options asiatiques)
    int _nb_paths = 0;                 // nombre de chemins deja generes
    double _mean_payoff = 0.0;         // moyenne des payoffs actualises = prix estime
    double _payoff_m2 = 0.0;           // somme des carres des ecarts a la moyenne (pour la variance)

public:
    // Constructeur : prepare les coefficients des pas de temps.
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    // Renvoie le nombre de chemins deja generes.
    int getNbPaths() const;

    // Genere nb_paths nouveaux chemins et met a jour l'estimation du prix.
    void generate(int nb_paths);
    // Renvoie le prix estime (exception si aucun chemin n'a ete genere).
    double operator()() const;
    // Renvoie l'intervalle de confiance a 95 % : {borne inferieure, borne superieure}.
    std::vector<double> confidenceInterval() const;
};

#endif
