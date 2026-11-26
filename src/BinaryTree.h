#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>
#include <iostream>
#include <sstream>
#include <string>

// Arbre binaire generique utilise par la methode CRR.
// Template : declaration ET definition dans le .h (cf. cours).
template <typename T>
class BinaryTree
{
private:
    int _depth;                          // N : nombre de pas de temps
    std::vector<std::vector<T>> _tree;   // ligne n : n + 1 noeuds

public:
    BinaryTree();

    void setDepth(int depth);
    void setNode(int n, int i, T value);
    T getNode(int n, int i) const;
    void display() const;
};

// ---------------- Implementation ----------------

template <typename T>
BinaryTree<T>::BinaryTree() : _depth(0)
{
    setDepth(0);
}

template <typename T>
void BinaryTree<T>::setDepth(int depth)
{
    _depth = depth;
    // resize gere lui-meme l'allocation et la liberation (STL).
    _tree.resize(_depth + 1);
    for (int n = 0; n <= _depth; n++)
    {
        _tree[n].resize(n + 1);
    }
}

template <typename T>
void BinaryTree<T>::setNode(int n, int i, T value)
{
    _tree[n][i] = value;
}

template <typename T>
T BinaryTree<T>::getNode(int n, int i) const
{
    return _tree[n][i];
}

template <typename T>
void BinaryTree<T>::display() const
{
    // Etape 1 : largeur maximale d'un noeud en nombre de caracteres
    // (methode indiquee par le professeur de TD).
    int largeur = 0;
    for (int n = 0; n <= _depth; n++)
    {
        for (int i = 0; i <= n; i++)
        {
            std::ostringstream flux;
            flux << _tree[n][i];
            int taille = (int)flux.str().size();
            if (taille > largeur)
            {
                largeur = taille;
            }
        }
    }

    int pas = largeur + 2; // ecart entre deux noeuds voisins d'une meme ligne

    // Etape 2 : affichage ligne par ligne, chaque noeud centre dans sa case.
    for (int n = 0; n <= _depth; n++)
    {
        // Decalage de la ligne pour former la pyramide.
        int decalage = (_depth - n) * pas / 2;
        std::cout << std::string(decalage, ' ');

        for (int i = 0; i <= n; i++)
        {
            std::ostringstream flux;
            flux << _tree[n][i];
            std::string texte = flux.str();

            int gauche = (largeur - (int)texte.size()) / 2;
            int droite = largeur - (int)texte.size() - gauche;
            std::cout << std::string(gauche, ' ') << texte << std::string(droite, ' ');

            if (i < n)
            {
                std::cout << "  ";
            }
        }
        std::cout << std::endl;
    }
}

#endif