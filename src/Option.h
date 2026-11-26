#ifndef OPTION_H
#define OPTION_H

#include <vector>

// Classe abstraite de base pour toutes les options du projet.
class Option
{
protected:
    // Protected (consigne du TD) : les classes filles peuvent lire _expiry.
    double _expiry;

public:
    Option(double expiry);
    virtual ~Option(); // destructeur virtuel : indispensable pour une classe de base polymorphe

    double getExpiry() const;

    // Fonction de payoff h(z) : pure virtuelle, chaque option concrete la definit.
    virtual double payoff(double z) const = 0;

    // Payoff sur un chemin complet. Par defaut : h(S_tm) (option europeenne).
    virtual double payoffPath(const std::vector<double>& path) const;

    // Indicateurs utilises par les pricers (CRR, Monte Carlo).
    virtual bool isAsianOption() const;
    virtual bool isAmericanOption() const;
};

#endif