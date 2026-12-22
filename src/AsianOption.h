#ifndef ASIANOPTION_H
#define ASIANOPTION_H

#include "Option.h"
#include <vector>

// Classe abstraite : option asiatique (le payoff depend de la moyenne du chemin).
class AsianOption : public Option
{
private:
    std::vector<double> _time_steps; // dates d'observation (t1, ..., tm)

public:
    // Constructeur : prend les dates d'observation, l'echeance est la derniere date tm.
    AsianOption(const std::vector<double>& time_steps);

    // Renvoie les dates d'observation (t1, ..., tm).
    std::vector<double> getTimeSteps() const;

    // Payoff sur le chemin : h(moyenne des S_tk).
    // "final" : les classes filles ne peuvent plus la redefinir.
    double payoffPath(std::vector<double> path) const override final;

    // Une option asiatique renvoie true.
    bool isAsianOption() const override;
};

#endif
