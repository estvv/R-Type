/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Zipper
*/

#pragma once

#include "ecs/Zipper.hpp"

#include <algorithm>

namespace engine::ecs
{
    //! ici en gros on mets en lien tout les tuples
    //! tout le début / fin des containers, la taille minimale, et les containers eux mêmes
    template <class... Containers>
    Zipper<Containers...>::Zipper(Containers &...cs) :
        _size(Zipper::_computeSize(cs...)),
        _containers(cs...),
        _begin(Zipper::_computeBegin(cs...)),
        _end(Zipper::_computeEnd(cs...))
    {
    }

    template <class... Containers>
    auto Zipper<Containers...>::begin(void) -> iterator
    {
        return iterator(this->_begin, this->_size);
    }

    template <class... Containers>
    auto Zipper<Containers...>::end(void) -> iterator
    {
        return iterator(this->_end, this->_size, this->_size);
    }

    template <class... Containers>
    auto Zipper<Containers...>::_computeSize(Containers &...cs) -> std::size_t
    {
        return std::min({cs.size()...});
    }

    template <class... Containers>
    auto Zipper<Containers...>::_computeBegin(Containers &...cs) -> iterator_tuple
    {
        return std::make_tuple(cs.begin()...);
    }

    template <class... Containers>
    auto Zipper<Containers...>::_computeEnd(Containers &...cs) -> iterator_tuple
    {
        return std::make_tuple(cs.end()...);
    }
}
