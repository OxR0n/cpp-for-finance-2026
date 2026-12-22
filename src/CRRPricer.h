#ifndef CRRPRICER_H
#define CRRPRICER_H

#include "Option.h"
#include "BinaryTree.h"

// Pricer par le modele binomial de Cox-Ross-Rubinstein (CRR).
class CRRPricer
{
private:
    Option* _option; // Pointeur non proprietaire : l'option doit rester vivante pendant l'utilisation du pricer.
    int _depth;            // N : nombre de pas
    double _asset_price;   // S0
    double _up;            // U
    double _down;          // D
    double _interest_rate; // R

    BinaryTree<double> _tree;     // prix H(n, i) a chaque noeud
    BinaryTree<bool> _exercise;   // politique d'exercice (options americaines)
    bool _computed;               // true si compute() a deja ete appele

    // Verifie l'option et la profondeur (et refuse les options asiatiques).
    void validateInputs() const;
    // Verifie la condition de non-arbitrage D < R < U.
    void checkArbitrage() const;

public:
    // Constructeur avec U, D, R donnes directement.
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate);

    // Surcharge : U, D, R sont calcules a partir de r et sigma (approximation de Black-Scholes).
    CRRPricer(Option* option, int depth, double asset_price,
              double r, double volatility);

    // Remplit l'arbre des prix par recurrence arriere (procedure CRR).
    void compute();
    // Renvoie H(n, i) ; au pas n, i est le nombre de hausses du sous-jacent.
    double get(int n, int i);
    // Renvoie true si exercer tout de suite est optimal au noeud (n, i).
    bool getExercise(int n, int i);

    // Renvoie le prix H(0, 0). Si closed_form = true, utilise la formule fermee.
    double operator()(bool closed_form = false);
};

#endif
