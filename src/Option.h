#ifndef OPTION_H
#define OPTION_H

#include <vector>

// Classe abstraite de base : toutes les options du projet heritent de Option.
class Option
{
protected:
    double _expiry; // date d'echeance T

public:
    // Constructeur : stocke l'echeance T.
    Option(double expiry);
    // Destructeur virtuel : obligatoire car on supprime des options via un Option*.
    virtual ~Option();

    // Renvoie l'echeance T.
    double getExpiry() const;

    // Payoff h(z) de l'option. Pure virtuelle : chaque option fille l'ecrit.
    virtual double payoff(double z) const = 0;

    // Payoff sur un chemin (S_t1, ..., S_tm). Par defaut : h(S_tm).
    virtual double payoffPath(std::vector<double> path) const;

    // Renvoie true si l'option est asiatique (false par defaut).
    virtual bool isAsianOption() const;
    // Renvoie true si l'option est americaine (false par defaut).
    virtual bool isAmericanOption() const;
};

#endif
