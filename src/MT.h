#ifndef MT_H
#define MT_H

#include <random>

// Singleton : une seule instance de std::mt19937 dans tout le programme.
class MT
{
private:
    static std::mt19937 _gen;

    MT() {} // constructeur prive : personne ne peut creer un MT directement

    // Acces a l'unique instance.
    static MT& getInstance();

    // On interdit la copie et l'affectation pour garantir l'unicite.
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

public:
    static void reseed(); // Redemarre la sequence de tirages a partir de la graine fixe.
    static double rand_unif(); // U([0, 1])
    static double rand_norm(); // N(0, 1)
};

#endif
