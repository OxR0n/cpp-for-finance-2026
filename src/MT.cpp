#include "MT.h"

namespace
{
constexpr std::mt19937::result_type seed = 1984;
}

MT::MT() : _generator(seed)
{
}

MT& MT::getInstance()
{
    // Variable locale static : creee une seule fois, detruite a la fin du programme.
    static MT instance;
    return instance;
}

void MT::reseed()
{
    getInstance()._generator.seed(seed);
}

double MT::rand_unif()
{
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._generator);
}

double MT::rand_norm()
{
    std::normal_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._generator);
}
