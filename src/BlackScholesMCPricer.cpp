#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
                                         double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price)
{
    if (_option == nullptr)
    {
        throw std::invalid_argument("Le pricer Monte Carlo requiert une option.");
    }

    const double expiry = _option->getExpiry();
    _discount_factor = std::exp(-interest_rate * expiry);
    std::vector<double> observation_times;
    if (_option->isAsianOption())
    {
        const auto* asian_option = dynamic_cast<const AsianOption*>(_option);
        if (asian_option == nullptr)
        {
            throw std::invalid_argument("Une option asiatique doit fournir ses dates d'observation.");
        }
        observation_times = asian_option->getTimeSteps();
    }
    else
    {
        observation_times.push_back(expiry);
    }

    // Les coefficients de chaque pas sont les memes pour tous les chemins.
    _time_steps.reserve(observation_times.size());
    const double drift_rate = interest_rate - volatility * volatility / 2.0;
    double previous_time = 0.0;
    for (double time : observation_times)
    {
        const double dt = time - previous_time;
        _time_steps.push_back({drift_rate * dt, volatility * std::sqrt(dt)});
        previous_time = time;
    }
}

int BlackScholesMCPricer::getNbPaths() const
{
    return _nb_paths;
}

void BlackScholesMCPricer::generate(int nb_paths)
{
    for (int i = 0; i < nb_paths; i++)
    {
        std::vector<double> path;
        path.reserve(_time_steps.size());
        double asset_price = _initial_price;

        for (const TimeStep& step : _time_steps)
        {
            asset_price *= std::exp(step.drift + step.diffusion * MT::rand_norm());
            path.push_back(asset_price);
        }

        const double discounted_payoff = _discount_factor * _option->payoffPath(std::move(path));
        _payoff_sum += discounted_payoff;
        _squared_payoff_sum += discounted_payoff * discounted_payoff;
        _nb_paths++;
    }
}

double BlackScholesMCPricer::operator()() const
{
    if (_nb_paths == 0)
    {
        throw std::logic_error("Prix indefini : aucun chemin genere.");
    }
    return _payoff_sum / _nb_paths;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
    if (_nb_paths < 2)
    {
        throw std::logic_error("Il faut au moins 2 chemins pour un intervalle de confiance.");
    }

    const double sample_size = _nb_paths;
    const double mean = _payoff_sum / sample_size;
    // L'arrondi peut donner une variance legerement negative pour un payoff constant.
    const double variance = (_squared_payoff_sum - sample_size * mean * mean) / (sample_size - 1.0);
    const double half_width = 1.96 * std::sqrt(std::max(variance, 0.0) / sample_size);
    return {mean - half_width, mean + half_width};
}
