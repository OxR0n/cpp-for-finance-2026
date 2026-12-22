#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Arbre binaire generique utilise par la methode CRR.
// Classe template : la declaration ET la definition sont dans le .h.
template <typename T>
class BinaryTree
{
private:
    int _depth;                         // N : nombre de pas de temps
    std::vector<std::vector<T>> _tree;   // le niveau n contient n + 1 noeuds

public:
    // Constructeur : cree un arbre de profondeur 0 (un seul noeud).
    BinaryTree();

    // Change la profondeur N et redimensionne l'arbre.
    void setDepth(int depth);
    // Ecrit la valeur au noeud (n, i).
    void setNode(int n, int i, T value);
    // Lit la valeur au noeud (n, i).
    T getNode(int n, int i) const;
    // Affiche l'arbre sous forme de triangle dans la console.
    void display() const;
};

// Constructeur : on part d'un arbre de profondeur 0.
template <typename T>
BinaryTree<T>::BinaryTree() : _depth(0)
{
    setDepth(0);
}

// L'arbre a depth + 1 niveaux et le niveau n a n + 1 cases.
// Si on reduit la profondeur, resize() supprime les niveaux en trop.
// Si on l'augmente, on ajoute les nouveaux niveaux un par un (remplis avec T()).
// Les valeurs deja presentes dans les niveaux gardes ne sont pas effacees.
template <typename T>
void BinaryTree<T>::setDepth(int depth)
{
    if (depth < 0)
    {
        throw std::invalid_argument("La profondeur de l'arbre doit etre positive ou nulle.");
    }

    const auto level_count = static_cast<std::size_t>(depth) + 1;
    if (level_count < _tree.size())
    {
        _tree.resize(level_count);
    }
    else
    {
        _tree.reserve(level_count);
        while (_tree.size() < level_count)
        {
            _tree.emplace_back(_tree.size() + 1);
            _depth = static_cast<int>(_tree.size() - 1);
        }
    }
    _depth = depth;
}

// On ecrit dans _tree[n][i]. at() leve une exception si l'indice est hors de l'arbre.
template <typename T>
void BinaryTree<T>::setNode(int n, int i, T value)
{
    _tree.at(n).at(i) = value;
}

// On renvoie _tree[n][i]. at() leve une exception si l'indice est hors de l'arbre.
template <typename T>
T BinaryTree<T>::getNode(int n, int i) const
{
    return _tree.at(n).at(i);
}

// Affichage en triangle :
// 1) on cherche la valeur la plus longue pour donner la meme largeur a tous les noeuds,
// 2) on decale chaque ligne vers la droite pour centrer le triangle,
// 3) on ecrit les valeurs de la ligne, chacune centree dans sa case.
template <typename T>
void BinaryTree<T>::display() const
{
    std::size_t node_width = 0;
    for (const auto& level : _tree)
    {
        for (const auto& value : level)
        {
            std::ostringstream output;
            output << value;
            node_width = std::max(node_width, output.str().size());
        }
    }

    const std::size_t node_spacing = node_width + 2;
    const auto depth = static_cast<std::size_t>(_depth);
    for (std::size_t n = 0; n <= depth; n++)
    {
        const auto& level = _tree[n];
        const std::size_t indentation = (depth - n) * node_spacing / 2;
        std::cout << std::string(indentation, ' ');

        for (std::size_t i = 0; i < level.size(); i++)
        {
            std::ostringstream output;
            output << level[i];
            const std::string label = output.str();
            const std::size_t padding = node_width - label.size();
            const std::size_t left_padding = padding / 2;
            std::cout << std::string(left_padding, ' ') << label << std::string(padding - left_padding, ' ');

            if (i + 1 < level.size())
            {
                std::cout << "  ";
            }
        }
        std::cout << '\n';
    }
}

#endif
