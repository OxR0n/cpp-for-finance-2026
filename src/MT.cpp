#include "MT.h"

// Le generateur est cree une seule fois, avec une graine fixe (resultats reproductibles).
std::mt19937 MT::_gen(1984);

// Renvoie l'unique instance : la variable static locale est creee au premier appel
// puis reutilisee a chaque appel suivant.
MT& MT::getInstance()
{
    static MT instance;
    return instance;
}

// Remet le generateur a sa graine de depart (1984) : les tirages recommencent
// depuis le debut, pratique pour refaire exactement la meme simulation.
void MT::reseed()
{
    std::random_device rd;
    _gen.seed(1984);
}

// On transforme un tirage du generateur en nombre uniforme entre 0 et 1.
double MT::rand_unif()
{
    std::uniform_real_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._gen);
}

// On transforme un tirage du generateur en nombre de loi normale N(0, 1).
double MT::rand_norm()
{
    std::normal_distribution<double> distribution(0.0, 1.0);
    return distribution(getInstance()._gen);
}
