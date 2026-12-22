#ifndef MT_H
#define MT_H

#include <random>

// Singleton : une seule instance de std::mt19937 dans tout le programme.
class MT
{
private:
    static std::mt19937 _gen; // l'unique generateur, partage par tout le programme

    // Constructeur prive : impossible de creer un MT depuis l'exterieur.
    MT() {}

    // Renvoie l'unique instance de MT (creee au premier appel).
    static MT& getInstance();

    // Copie et affectation interdites : on ne peut pas dupliquer le generateur.
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

public:
    // Redemarre la sequence de tirages a partir de la graine fixe.
    static void reseed();
    // Tire un nombre suivant la loi uniforme U([0, 1]).
    static double rand_unif();
    // Tire un nombre suivant la loi normale N(0, 1).
    static double rand_norm();
};

#endif
