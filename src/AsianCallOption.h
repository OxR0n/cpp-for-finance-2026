#ifndef ASIANCALLOPTION_H
#define ASIANCALLOPTION_H

#include "AsianOption.h"

// Call asiatique : payoff max(moyenne - K, 0).
class AsianCallOption : public AsianOption
{
private:
    double _strike; // prix d'exercice K

public:
    // Constructeur : dates d'observation + strike.
    AsianCallOption(const std::vector<double>& time_steps, double strike);

    // Payoff du call : max(z - K, 0), avec z la moyenne du chemin.
    double payoff(double z) const override;
};

#endif
