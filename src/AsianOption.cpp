#include "AsianOption.h"

AsianOption::AsianOption(const std::vector<double>& time_steps)
    : Option(time_steps.back()), _time_steps(time_steps)
{
    // La maturity est la derniere date du chemin.
}

std::vector<double> AsianOption::getTimeSteps() const
{
    return _time_steps;
}

double AsianOption::payoffPath(const std::vector<double>& path) const
{
    // h(chemin) = h(moyenne des prix), h etant le payoff(double) de la classe fille.
    double somme = 0.0;
    for (int k = 0; k < (int)path.size(); k++)
    {
        somme += path[k];
    }
    double moyenne = somme / path.size();
    return payoff(moyenne);
}

bool AsianOption::isAsianOption() const
{
    return true;
}