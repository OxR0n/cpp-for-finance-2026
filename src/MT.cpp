#include "MT.h"

MT::MT() : _generator(std::random_device{}())
{
    // Graine aleatoire fournie par random_device.
}

MT& MT::getInstance()
{
    // Variable locale static : creee une seule fois, detruite a la fin du programme.
    static MT instance;
    return instance;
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