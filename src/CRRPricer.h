#ifndef CRRPRICER_H
#define CRRPRICER_H

#include "Option.h"
#include "BinaryTree.h"

// Pricer par le modele binomial de Cox-Ross-Rubinstein.
class CRRPricer
{
private:
    Option* _option; // Pointeur non proprietaire, l'option doit rester vivante pendant l'utilisation du pricer.
    int _depth;
    double _asset_price;
    double _up;
    double _down;
    double _interest_rate;

    BinaryTree<double> _tree;     // prix H(n, i)
    BinaryTree<bool> _exercise;   // politique d'exercice (options americaines)
    bool _computed;               // compute() a-t-il deja ete appele ?

    void validateInputs() const;
    void checkArbitrage() const;

public:
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate);

    // Surcharge : approximation de Black-Scholes (U, D, R calcules avec r et sigma).
    CRRPricer(Option* option, int depth, double asset_price,
              double r, double volatility);

    void compute();
    // Au pas n, i designe le nombre de hausses du sous-jacent.
    double get(int n, int i);
    // Vrai si l'exercice immediat est optimal au noeud (n, i).
    bool getExercise(int n, int i);

    // closed_form = true : formule fermee du modele CRR (options europeennes).
    double operator()(bool closed_form = false);
};

#endif