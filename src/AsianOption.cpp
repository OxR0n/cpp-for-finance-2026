#include "AsianOption.h"
#include <stdexcept>

// Fonction utilitaire (hors de la classe, absente du .h) : verifie la liste
// des dates puis renvoie la derniere. Elle est appelee avant de construire
// Option, sinon time_steps.back() planterait sur une liste vide.
double derniereDateAsiatique(const std::vector<double>& time_steps)
{
    if (time_steps.empty())
    {
        throw std::invalid_argument("Une option asiatique doit avoir au moins une date.");
    }
    if (time_steps.back() < 0.0)
    {
        throw std::invalid_argument("L'expiry (derniere date) doit etre positive.");
    }
    return time_steps.back();
}

AsianOption::AsianOption(const std::vector<double>& time_steps)
    : Option(derniereDateAsiatique(time_steps)), _time_steps(time_steps)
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