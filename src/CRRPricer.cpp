#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>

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
        std::exp((r - volatility * volatility / 2.0) * (option->getExpiry() / depth)
                 + volatility * std::sqrt(option->getExpiry() / depth)) - 1.0,
        std::exp((r - volatility * volatility / 2.0) * (option->getExpiry() / depth)
                 - volatility * std::sqrt(option->getExpiry() / depth)) - 1.0,
        std::exp(r * (option->getExpiry() / depth)) - 1.0)
{
}

void CRRPricer::compute()
{
    double q = (_interest_rate - _down) / (_up - _down); // probabilite risque-neutre
    bool americaine = _option->isAmericanOption();

    // Etape 1 : valeurs a l'expiry N, h(S(N, i)).
    for (int i = 0; i <= _depth; i++)
    {
        double S = _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, _depth - i);
        double valeur = _option->payoff(S);
        _tree.setNode(_depth, i, valeur);
        if (americaine)
        {
            // A l'expiry, valeur intrinseque = valeur de continuation : on exerce.
            _exercise.setNode(_depth, i, true);
        }
    }

    // Etape 2 : induction a rebours, de n = N-1 jusqu'a 0.
    for (int n = _depth - 1; n >= 0; n--)
    {
        for (int i = 0; i <= n; i++)
        {
            double continuation = (q * _tree.getNode(n + 1, i + 1)
                                   + (1.0 - q) * _tree.getNode(n + 1, i))
                                  / (1.0 + _interest_rate);

            if (americaine)
            {
                double S = _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, n - i);
                double intrinseque = _option->payoff(S);

                if (intrinseque >= continuation)
                {
                    _tree.setNode(n, i, intrinseque);
                    _exercise.setNode(n, i, true);
                }
                else
                {
                    _tree.setNode(n, i, continuation);
                    _exercise.setNode(n, i, false);
                }
            }
            else
            {
                _tree.setNode(n, i, continuation);
            }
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

        double q = (_interest_rate - _down) / (_up - _down);
        double somme = 0.0;
        double coeff = 1.0; // coefficient binomial C(N, 0)

        for (int i = 0; i <= _depth; i++)
        {
            double S = _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, _depth - i);
            somme += coeff * std::pow(q, i) * std::pow(1.0 - q, _depth - i) * _option->payoff(S);

            // Mise a jour iterative : C(N, i+1) = C(N, i) * (N - i) / (i + 1).
            coeff = coeff * (_depth - i) / (i + 1.0);
        }
        return somme / std::pow(1.0 + _interest_rate, _depth);
    }

    if (!_computed)
    {
        compute();
    }
    return _tree.getNode(0, 0);
}