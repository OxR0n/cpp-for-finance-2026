#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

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
    const double drift_rate = interest_rate - volatility * volatility * 0.5;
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
        _terminal_step = {drift_rate * expiry, volatility * std::sqrt(expiry)};
        return;
    }

    // Les coefficients de chaque pas sont les memes pour tous les chemins.
    _time_steps.reserve(observation_times.size());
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
    const double inv_nb_steps = _time_steps.empty() ? 0.0 : 1.0 / _time_steps.size();
    for (int i = 0; i < nb_paths; i++)
    {
        double asset_price = _initial_price;
        double payoff;
        if (_time_steps.empty())
        {
            asset_price *= std::exp(_terminal_step.drift + _terminal_step.diffusion * MT::rand_norm());
            payoff = _option->payoff(asset_price);
        }
        else
        {
            // Le sujet impose la moyenne arithmetique dans AsianOption::payoffPath() (final).
            double price_sum = 0.0;
            for (const TimeStep& step : _time_steps)
            {
                asset_price *= std::exp(step.drift + step.diffusion * MT::rand_norm());
                price_sum += asset_price;
            }
            payoff = _option->payoff(price_sum * inv_nb_steps);
        }

        // Welford : mise a jour de la moyenne et de la somme des ecarts au carre.
        const double discounted_payoff = _discount_factor * payoff;
        _nb_paths++;
        const double delta = discounted_payoff - _mean_payoff;
        _mean_payoff += delta / _nb_paths;
        _payoff_m2 += delta * (discounted_payoff - _mean_payoff);
    }
}

double BlackScholesMCPricer::operator()() const
{
    if (_nb_paths == 0)
    {
        throw std::logic_error("Prix indefini : aucun chemin genere.");
    }
    return _mean_payoff;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
    if (_nb_paths < 2)
    {
        throw std::logic_error("Il faut au moins 2 chemins pour un intervalle de confiance.");
    }

    const double sample_size = _nb_paths;
    const double denominator = sample_size * (sample_size - 1.0);
    const double half_width = 1.96 * std::sqrt(std::max(_payoff_m2, 0.0) / denominator);
    return {_mean_payoff - half_width, _mean_payoff + half_width};
}
