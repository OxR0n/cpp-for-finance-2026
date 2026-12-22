#include "AsianOption.h"
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace
{
// Fonction d'aide : verifie que les dates sont valides (non vides, >= 0, croissantes)
// et renvoie la derniere date, qui sert d'echeance T.
double lastObservationTime(const std::vector<double>& time_steps)
{
    if (time_steps.empty())
    {
        throw std::invalid_argument("Il faut au moins une date d'observation.");
    }

    double previous_time = 0.0;
    for (double time : time_steps)
    {
        if (!std::isfinite(time) || time < previous_time)
        {
            throw std::invalid_argument("Les dates d'observation doivent etre finies, positives ou nulles, et croissantes.");
        }
        previous_time = time;
    }
    return previous_time;
}
}

// Constructeur : l'echeance passee a Option est la derniere date d'observation,
// puis on stocke toutes les dates.
AsianOption::AsianOption(const std::vector<double>& time_steps)
    : Option(lastObservationTime(time_steps)), _time_steps(time_steps)
{
}

// Getter des dates d'observation.
std::vector<double> AsianOption::getTimeSteps() const
{
    return _time_steps;
}

// On fait la moyenne arithmetique des prix du chemin avec std::accumulate,
// puis on applique le payoff de l'option (call ou put) a cette moyenne.
double AsianOption::payoffPath(std::vector<double> path) const
{
    if (path.empty())
    {
        throw std::invalid_argument("Le chemin doit contenir au moins un prix.");
    }
    const double average_price = std::accumulate(path.begin(), path.end(), 0.0) / path.size();
    return payoff(average_price);
}

// Une option asiatique renvoie true (utilise par CRR pour la refuser).
bool AsianOption::isAsianOption() const
{
    return true;
}
