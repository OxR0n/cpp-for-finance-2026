#include "MT.h"

std::mt19937 MT::_gen(1984);

MT& MT::getInstance()
{
    // Variable locale static : creee une seule fois, detruite a la fin du programme.
    static MT instance;
    return instance;
}

void MT::reseed()
{
    std::random_device rd;
    _gen.seed(1984);
}

double MT::rand_unif()
{
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._gen);
}

double MT::rand_norm()
{
    std::normal_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._gen);
}
