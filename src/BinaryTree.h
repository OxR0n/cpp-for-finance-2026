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
// Template : declaration ET definition dans le .h.
template <typename T>
class BinaryTree
{
private:
    int _depth;                         // N : nombre de pas de temps
    std::vector<std::vector<T>> _tree;   // ligne n : n + 1 noeuds

public:
    BinaryTree();

    void setDepth(int depth);
    void setNode(int n, int i, T value);
    T getNode(int n, int i) const;
    void display() const;
};

template <typename T>
BinaryTree<T>::BinaryTree() : _depth(0)
{
    setDepth(0);
}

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

template <typename T>
void BinaryTree<T>::setNode(int n, int i, T value)
{
    _tree.at(n).at(i) = value;
}

template <typename T>
T BinaryTree<T>::getNode(int n, int i) const
{
    return _tree.at(n).at(i);
}

template <typename T>
void BinaryTree<T>::display() const
{
    // Une largeur commune permet de centrer les noeuds, meme avec des valeurs de tailles differentes.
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
