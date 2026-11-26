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

    // Deja virtuelle dans Option : on ne repete pas le mot-cle virtual (consigne).
    double payoffPath(const std::vector<double>& path) const override;

    bool isAsianOption() const override;
};

#endif