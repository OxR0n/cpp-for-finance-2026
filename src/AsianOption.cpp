#include "AsianOption.h"
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace
{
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

AsianOption::AsianOption(const std::vector<double>& time_steps)
    : Option(lastObservationTime(time_steps)), _time_steps(time_steps)
{
}

std::vector<double> AsianOption::getTimeSteps() const
{
    return _time_steps;
}

double AsianOption::payoffPath(std::vector<double> path) const
{
    if (path.empty())
    {
        throw std::invalid_argument("Le chemin doit contenir au moins un prix.");
    }
    const double average_price = std::accumulate(path.begin(), path.end(), 0.0) / path.size();
    return payoff(average_price);
}

bool AsianOption::isAsianOption() const
{
    return true;
}
