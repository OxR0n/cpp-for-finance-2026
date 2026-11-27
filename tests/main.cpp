#include <iostream>
#include <vector>
#include "CallOption.h"
#include "PutOption.h"
#include "EuropeanDigitalCallOption.h"
#include "AsianCallOption.h"
#include "AmericanPutOption.h"
#include "BlackScholesPricer.h"
#include "CRRPricer.h"
#include "BlackScholesMCPricer.h"

int main()
{
    // Partie I : Black-Scholes
    CallOption call(1.0, 100.0); // (expiry, strike)
    BlackScholesPricer bs(&call, 100.0, 0.05, 0.2);
    std::cout << "BS call : " << bs() << ", delta : " << bs.delta() << std::endl;

    // Partie II : CRR
    CRRPricer crr(&call, 5, 100.0, 0.1, -0.1, 0.05);
    crr.compute();
    std::cout << "CRR call : " << crr() << std::endl;
    std::cout << "CRR closed form : " << crr(true) << std::endl;

    // Affichage de l'arbre (via un BinaryTree<double> rempli a la main)
    BinaryTree<double> arbre;
    arbre.setDepth(2);
    arbre.setNode(0, 0, 0.0);
    arbre.setNode(1, 0, 1.0);
    arbre.setNode(1, 1, 36.0);
    arbre.setNode(2, 0, 35.0);
    arbre.setNode(2, 1, 902.0);
    arbre.setNode(2, 2, 2.0);
    arbre.display();

    // Partie III : Monte Carlo
    BlackScholesMCPricer mc(&call, 100.0, 0.05, 0.2);
    mc.generate(100000);
    std::cout << "MC call : " << mc() << " (" << mc.getNbPaths() << " chemins)" << std::endl;
    std::vector<double> ic = mc.confidenceInterval();
    std::cout << "IC 95% : [" << ic[0] << ", " << ic[1] << "]" << std::endl;

    // Option asiatique
    std::vector<double> dates;
    dates.push_back(0.25);
    dates.push_back(0.5);
    dates.push_back(0.75);
    dates.push_back(1.0);
    AsianCallOption asian(dates, 100.0);
    BlackScholesMCPricer mc_asian(&asian, 100.0, 0.05, 0.2);
    mc_asian.generate(100000);
    std::cout << "MC asian : " << mc_asian() << std::endl;

    // Partie IV : americaine
    AmericanPutOption am_put(1.0, 100.0); // (expiry, strike)
    CRRPricer crr_am(&am_put, 100, 100.0, 0.05, 0.2);
    std::cout << "CRR americain : " << crr_am() << std::endl;
    std::cout << "Exercice au noeud (0,0) : " << crr_am.getExercise(0, 0) << std::endl;

    return 0;
}