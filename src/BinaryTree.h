#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>
#include <iostream>
#include <sstream>
#include <string>

// Arbre binaire generique utilise par la methode CRR.
// Template : declaration ET definition dans le .h.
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
    // Partie 1 (Figure 2 du sujet) : les valeurs brutes, une ligne par pas n.
    for (int n = 0; n <= _depth; n++)
    {
        for (int i = 0; i <= n; i++)
        {
            std::cout << _tree[n][i] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl << std::endl;

    // Partie 2 : la pyramide avec les branches / et \.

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

    // Largeur impaire : chaque case a un vrai milieu, les branches tombent juste.
    if (largeur % 2 == 0)
    {
        largeur = largeur + 1;
    }

    // Etape 2 : ecart horizontal entre un noeud et chacun de ses deux fils.
    // Il vaut au moins 2 pour laisser la place aux caracteres / et \.
    int demi = (largeur + 3) / 2;
    int taille_ligne = largeur + 2 * _depth * demi + 1;

    // Etape 3 : on prepare chaque ligne remplie d'espaces,
    // puis on y place les valeurs et les branches.
    for (int n = 0; n <= _depth; n++)
    {
        std::string ligne(taille_ligne, ' ');
        std::string branches(taille_ligne, ' ');

        for (int i = 0; i <= n; i++)
        {
            std::ostringstream flux;
            flux << _tree[n][i];
            std::string texte = flux.str();

            // Debut de la case du noeud (n, i), puis texte centre dans la case.
            int debut = (_depth - n + 2 * i) * demi;
            int position = debut + (largeur - (int)texte.size()) / 2;
            for (int k = 0; k < (int)texte.size(); k++)
            {
                ligne[position + k] = texte[k];
            }

            // Branches vers les deux fils (n + 1, i) et (n + 1, i + 1),
            // sauf pour la derniere ligne qui n'a pas de fils.
            if (n < _depth)
            {
                int centre = debut + largeur / 2;
                branches[centre - (demi + 1) / 2] = '/';
                branches[centre + (demi + 1) / 2] = '\\';
            }
        }

        std::cout << ligne << std::endl;
        if (n < _depth)
        {
            std::cout << branches << std::endl;
        }
    }
}

#endif