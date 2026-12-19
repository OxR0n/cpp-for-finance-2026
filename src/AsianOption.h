#ifndef ASIANOPTION_H
#define ASIANOPTION_H

#include "Option.h"
#include <vector>

// Classe abstraite : option asiatique (payoff sur la moyenne du chemin).
class AsianOption : public Option
{
private:
    std::vector<double> _time_steps; // (t1, ..., tm)

public:
    AsianOption(const std::vector<double>& time_steps);

    std::vector<double> getTimeSteps() const;

    // La formule du payoff sur le chemin est commune a toutes les options asiatiques.
    double payoffPath(std::vector<double> path) const override final;

    bool isAsianOption() const override;
};

#endif
