#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <cmath>
#include <stdexcept>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
                                           double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price), _interest_rate(interest_rate),
      _volatility(volatility), _nb_paths(0), _sum(0.0), _sum_sq(0.0)
{
    if (_option->isAsianOption())
    {
        // isAsianOption() garantit que le cast est sur.
        AsianOption* asiatique = static_cast<AsianOption*>(_option);
        _time_steps = asiatique->getTimeSteps();
    }
    else
    {
        // Option europeenne : un seul pas, m = 1.
        _time_steps.push_back(_option->getExpiry());
    }
}

int BlackScholesMCPricer::getNbPaths() const
{
    return _nb_paths;
}

void BlackScholesMCPricer::generate(int nb_paths)
{
    double T = _option->getExpiry();
    double r = _interest_rate;
    double sigma = _volatility;
    double actualisation = std::exp(-r * T);

    for (int i = 0; i < nb_paths; i++)
    {
        // Chemin local : aucun chemin n'est stocke dans l'objet (consigne).
        std::vector<double> path;
        double S = _initial_price;
        double t_precedent = 0.0;

        for (int k = 0; k < (int)_time_steps.size(); k++)
        {
            double t = _time_steps[k];
            double dt = t - t_precedent;
            double Z = MT::rand_norm();

            // S_tk = S_t(k-1) * exp((r - sigma^2/2) dt + sigma sqrt(dt) Z)
            S = S * std::exp((r - sigma * sigma / 2.0) * dt + sigma * std::sqrt(dt) * Z);
            path.push_back(S);
            t_precedent = t;
        }

        // Mise a jour de l'estimation sans conserver le chemin.
        double payoff_actualise = actualisation * _option->payoffPath(path);
        _sum += payoff_actualise;
        _sum_sq += payoff_actualise * payoff_actualise;
        _nb_paths++;
    }
}

double BlackScholesMCPricer::operator()() const
{
    if (_nb_paths == 0)
    {
        throw std::logic_error("Prix indefini : aucun chemin genere.");
    }
    return _sum / _nb_paths;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
    if (_nb_paths < 2)
    {
        throw std::logic_error("Il faut au moins 2 chemins pour un intervalle de confiance.");
    }

    double n = (double)_nb_paths;
    double moyenne = _sum / n;

    // Variance empirique sans biais : (somme des carres - n * moyenne^2) / (n - 1).
    double variance = (_sum_sq - n * moyenne * moyenne) / (n - 1.0);
    if (variance < 0.0)
    {
        variance = 0.0; // protection contre les erreurs d'arrondi
    }

    double demi_largeur = 1.96 * std::sqrt(variance / n);

    std::vector<double> intervalle;
    intervalle.push_back(moyenne - demi_largeur);
    intervalle.push_back(moyenne + demi_largeur);
    return intervalle;
}