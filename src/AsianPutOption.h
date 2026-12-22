#ifndef ASIANPUTOPTION_H
#define ASIANPUTOPTION_H

#include "AsianOption.h"

// Put asiatique : payoff max(K - moyenne, 0).
class AsianPutOption : public AsianOption
{
private:
    double _strike; // prix d'exercice K

public:
    // Constructeur : dates d'observation + strike.
    AsianPutOption(const std::vector<double>& time_steps, double strike);

    // Payoff du put : max(K - z, 0), avec z la moyenne du chemin.
    double payoff(double z) const override;
};

#endif
