#include <iostream>
#include <vector>
#include "CallOption.h"
#include "PutOption.h"
#include "AsianCallOption.h"
#include "AmericanPutOption.h"
#include "BlackScholesPricer.h"
#include "CRRPricer.h"
#include "BlackScholesMCPricer.h"

int main()
{
    const double spot = 100.0;
    const double strike = 100.0;
    const double expiry = 1.0;
    const double rate = 0.05;
    const double volatility = 0.2;
    CallOption call(expiry, strike);
    PutOption put(expiry, strike);

    // Comparaison des trois methodes sur le call et le put europeens.
    EuropeanVanillaOption* options[] = {&call, &put};
    for (EuropeanVanillaOption* option : options)
    {
        BlackScholesPricer bs(option, spot, rate, volatility);
        CRRPricer crr(option, 150, spot, rate, volatility);
        BlackScholesMCPricer mc(option, spot, rate, volatility);
        mc.generate(100000);
        const std::vector<double> confidence_interval = mc.confidenceInterval();

        std::cout << (option == &call ? "Call europeen" : "Put europeen") << '\n'
                  << "Black-Scholes : " << bs() << ", delta : " << bs.delta() << '\n'
                  << "CRR : " << crr() << ", formule fermee : " << crr(true) << '\n'
                  << "Monte Carlo : " << mc() << ", IC 95% : ["
                  << confidence_interval[0] << ", " << confidence_interval[1] << "]\n";
    }

    // Affichage de l'arbre (via un BinaryTree<double> rempli a la main)
    BinaryTree<double> tree;
    tree.setDepth(2);
    tree.setNode(0, 0, 0.0);
    tree.setNode(1, 0, 1.0);
    tree.setNode(1, 1, 36.0);
    tree.setNode(2, 0, 35.0);
    tree.setNode(2, 1, 902.0);
    tree.setNode(2, 2, 2.0);
    tree.display();

    // Option asiatique
    const std::vector<double> observation_times{0.25, 0.5, 0.75, 1.0};
    AsianCallOption asian(observation_times, strike);
    BlackScholesMCPricer mc_asian(&asian, spot, rate, volatility);
    mc_asian.generate(100000);
    std::cout << "MC asian : " << mc_asian() << std::endl;

    // Partie IV : americaine
    AmericanPutOption american_put(expiry, strike);
    CRRPricer american_pricer(&american_put, 150, spot, rate, volatility);
    std::cout << "CRR americain : " << american_pricer() << std::endl;
    std::cout << "Exercice au noeud (0,0) : " << american_pricer.getExercise(0, 0) << std::endl;

    return 0;
}
