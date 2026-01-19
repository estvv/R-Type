/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** SparseArray
*/

#pragma once

#include "ecs/SparseArray.hpp"

namespace engine::ecs
{
    template <typename Component>
    auto SparseArray<Component>::operator[](std::size_t i) -> value_type &
    {
        //! accéder à i fait qu'on augmente la taille à i + 1 si besoin et retourne une référence à l'élément
        this->_ensureSize(i + 1);

        return this->_data[i];
    }

    template <typename Component>
    auto SparseArray<Component>::operator[](std::size_t i) const -> const value_type &
    {
        //! Obliger de passer par une variable temporaire car on ne peut pas return un élément par référence car fonction const
        static const value_type empty{};

        if (i >= this->_data.size()) {
            return empty;
        }
        return this->_data[i];
    }

    template <typename Component>
    auto SparseArray<Component>::begin(void) -> iterator
    {
        return this->_data.begin();
    }

    template <typename Component>
    auto SparseArray<Component>::begin(void) const -> const_iterator
    {
        return this->_data.begin();
    }

    template <typename Component>
    auto SparseArray<Component>::cbegin(void) const -> const_iterator
    {
        return this->_data.cbegin();
    }

    template <typename Component>
    auto SparseArray<Component>::end(void) -> iterator
    {
        return this->_data.end();
    }

    template <typename Component>
    auto SparseArray<Component>::end(void) const -> const_iterator
    {
        return this->_data.end();
    }

    template <typename Component>
    auto SparseArray<Component>::cend(void) const -> const_iterator
    {
        return this->_data.cend();
    }

    template <typename Component>
    auto SparseArray<Component>::size(void) const noexcept -> size_type
    {
        return this->_data.size();
    }

    template <typename Component>
    auto SparseArray<Component>::insertAt(size_type pos, const Component &c) -> value_type &
    {
        this->_ensureSize(pos + 1);
        this->_data[pos] = c; //! ici juste une copie

        return this->_data[pos];
    }

    template <typename Component>
    auto SparseArray<Component>::insertAt(size_type pos, Component &&c) -> value_type &
    {
        this->_ensureSize(pos + 1);
        this->_data[pos] = std::move(c); //! ici on move carrément, on déplace

        return this->_data[pos];
    }

    template <typename Component>
    template <class... Params>
    auto SparseArray<Component>::emplaceAt(size_type pos, Params &&...p) -> value_type &
    {
        this->_ensureSize(pos + 1); //! on s'assure que la taille est suffisante
        //! ici std::forward permet de soit:
        //! si ce qui est passé est temporaire, on move
        //! si ce qui est passé est une variable, on copie
        //! car si on fait juste "this->_data[pos].emplace(p...);"" on force la copie et jcrois cpas ouf, vaut mieux faire de l'opti du move quand on peut
        this->_data[pos].emplace(std::forward<Params>(p)...);

        return this->_data[pos];
    }

    template <typename Component>
    auto SparseArray<Component>::erase(size_type pos) -> void
    {
        if (pos < this->_data.size()) {
            //! on reset l'optionnel à cet idx, il devient vide après (std::nullopt)
            this->_data[pos].reset();
        }
    }

    template <typename Component>
    auto SparseArray<Component>::_ensureSize(size_type s) -> void
    {
        if (this->_data.size() < s) {
            //! on resize le vector
            this->_data.resize(s);
        }
    }
}
