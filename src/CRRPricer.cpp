#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>
#include <vector>

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double up, double down, double interest_rate)
    : _option(option), _depth(depth), _asset_price(asset_price),
      _up(up), _down(down), _interest_rate(interest_rate), _computed(false)
{
    // Une option asiatique depend du chemin : incompatible avec CRR.
    if (_option->isAsianOption())
    {
        throw std::invalid_argument("CRR ne peut pas pricer une option asiatique.");
    }

    // Condition de non-arbitrage : D < R < U.
    if (!(down < interest_rate && interest_rate < up))
    {
        throw std::invalid_argument("Non-arbitrage viole : il faut D < R < U.");
    }

    _tree.setDepth(depth);
    _exercise.setDepth(depth);
}

// Constructeur delegue (C++11) : on calcule U, D, R puis on appelle l'autre constructeur.
CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double r, double volatility)
    : CRRPricer(option, depth, asset_price,
        std::expm1((r + volatility * volatility / 2.0) * (option->getExpiry() / depth)
                   + volatility * std::sqrt(option->getExpiry() / depth)),
        std::expm1((r + volatility * volatility / 2.0) * (option->getExpiry() / depth)
                   - volatility * std::sqrt(option->getExpiry() / depth)),
        std::expm1(r * (option->getExpiry() / depth)))
{
}

void CRRPricer::compute()
{
    const double up_probability = (_interest_rate - _down) / (_up - _down);
    const double down_probability = 1.0 - up_probability;
    const double risk_free_growth = 1.0 + _interest_rate;
    const bool is_american = _option->isAmericanOption();

    // On reutilise les puissances des facteurs 1 + U et 1 + D a chaque niveau.
    std::vector<double> up_prices(_depth + 1);
    std::vector<double> down_factors(_depth + 1);
    for (int i = 0; i <= _depth; i++)
    {
        up_prices[i] = _asset_price * std::pow(1.0 + _up, i);
        down_factors[i] = std::pow(1.0 + _down, i);
    }

    // A l'echeance, chaque noeud vaut son payoff.
    for (int i = 0; i <= _depth; i++)
    {
        const double asset_price = up_prices[i] * down_factors[_depth - i];
        _tree.setNode(_depth, i, _option->payoff(asset_price));
        if (is_american)
        {
            _exercise.setNode(_depth, i, true);
        }
    }

    for (int n = _depth - 1; n >= 0; n--)
    {
        for (int i = 0; i <= n; i++)
        {
            const double continuation_value = (up_probability * _tree.getNode(n + 1, i + 1)
                                             + down_probability * _tree.getNode(n + 1, i))
                                            / risk_free_growth;
            double option_value = continuation_value;

            if (is_american)
            {
                const double asset_price = up_prices[i] * down_factors[n - i];
                const double exercise_value = _option->payoff(asset_price);
                const bool should_exercise = exercise_value >= continuation_value;
                _exercise.setNode(n, i, should_exercise);
                option_value = should_exercise ? exercise_value : continuation_value;
            }
            _tree.setNode(n, i, option_value);
        }
    }

    _computed = true;
}

double CRRPricer::get(int n, int i)
{
    if (!_computed)
    {
        compute();
    }
    return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i)
{
    if (!_computed)
    {
        compute();
    }
    return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
    if (closed_form)
    {
        if (_option->isAmericanOption())
        {
            throw std::invalid_argument("Formule fermee reservee aux options europeennes.");
        }

        // Calcule les poids binomiaux en log pour eviter le debordement de C(N, i).
        const double log_spread = std::log(_up - _down);
        const double log_up_probability = std::log(_interest_rate - _down) - log_spread;
        const double log_down_probability = std::log(_up - _interest_rate) - log_spread;
        const double log_depth_factorial = std::lgamma(_depth + 1.0);
        double expected_payoff = 0.0;

        for (int i = 0; i <= _depth; i++)
        {
            const int down_steps = _depth - i;
            const double log_weight = log_depth_factorial - std::lgamma(i + 1.0)
                - std::lgamma(down_steps + 1.0) + i * log_up_probability + down_steps * log_down_probability;
            const double asset_price = _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, down_steps);
            expected_payoff += std::exp(log_weight) * _option->payoff(asset_price);
        }
        return expected_payoff / std::pow(1.0 + _interest_rate, _depth);
    }

    if (!_computed)
    {
        compute();
    }
    return _tree.getNode(0, 0);
}
