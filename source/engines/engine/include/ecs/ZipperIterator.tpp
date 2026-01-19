/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ZipperIterator
*/

#pragma once

#include "ecs/ZipperIterator.hpp"

namespace engine::ecs
{
    template <class... Containers>
    ZipperIterator<Containers...>::ZipperIterator(const ZipperIterator::iterator_tuple &it_tuple, std::size_t max) :
        _current(it_tuple), _max(max), _idx(0)
    {
        while (this->_idx < this->_max && !this->_allSet(ZipperIterator::_seq)) {
            this->_incrAll(ZipperIterator::_seq);
        }
    }

    template <class... Containers>
    ZipperIterator<Containers...>::ZipperIterator(const ZipperIterator &z) :
        _current(z._current), _max(z._max), _idx(z._idx)
    {
    }

    template <class... Containers>
    ZipperIterator<Containers...>::ZipperIterator(const ZipperIterator::iterator_tuple &it_tuple, std::size_t max, std::size_t idx) :
        _current(it_tuple), _max(max), _idx(idx)
    {
    }

    template <class... Containers>
    auto ZipperIterator<Containers...>::operator++(void) -> ZipperIterator &
    {
        //! incrémentation normale
        this->_incrAll(ZipperIterator::_seq);

        //! check si l'index i actuel, donc celui déjà incrémenté, est valide
        //! si ya un trou, on passe au suivant
        //! car on veut que tout les éléments soient valides
        //! Exemple:
        //! Entity A a un composant Position et un composant Velocity
        //! Entity B a un composant Position mais pas de composant Velocity
        //! Quand on arrive à l'itération de l'Entity B, on veut sauter car Velocity n'est pas set
        //! et donc on peut pas "extraire" une valeur valide
        while (this->_idx < this->_max && !this->_allSet(ZipperIterator::_seq)) {
            this->_incrAll(ZipperIterator::_seq);
        }
        return *this;
    }

    template <class... Containers>
    auto ZipperIterator<Containers...>::operator++(int) -> ZipperIterator
    {
        ZipperIterator temp = *this;

        //! applique le ++ sur l'itérateur
        ++(*this);

        //! Return l'ancienne valeur, comme un var++ normal
        return temp;
    }

    template <class... Containers>
    auto ZipperIterator<Containers...>::operator*(void) -> value_type
    {
        return this->_toValue(ZipperIterator::_seq);
    }

    template <class... Containers>
    auto ZipperIterator<Containers...>::operator->(void) -> value_type
    {
        return this->_toValue(ZipperIterator::_seq);
    }

    //! un index sequence est utile pour "déplier" des tuples
    //! genre ça va se baser sur this->_seq et ça permet d'aller de 0 à n-1
    //! où n est le nombre de conteneurs passés en template
    //! Example:
    //! si on a ZipperIterator<ContainerA, ContainerB, ContainerC>
    //! alors this->_seq va être équivalent à std::index_sequence<0, 1, 2>
    //! et ça permet d'accéder aux éléments des tuples this->_current
    template <class... Containers>
    template <std::size_t... Is>
    auto ZipperIterator<Containers...>::_incrAll([[maybe_unused]] std::index_sequence<Is...> is) -> void
    {
        //! ici en gros on applique le ++ sur tout les élements
        //! le Is va de 0 a n-1 (n = nombre de conteneur)
        //! et pour chaque Is on incrémente l'itérateur actuel
        //! càd qu'on get l'itérateur à l'index Is dans notre tuple actuel
        ((std::get<Is>(this->_current))++, ...);
        this->_idx++;
    }

    template <class... Containers>
    template <std::size_t... Is>
    auto ZipperIterator<Containers...>::_allSet([[maybe_unused]] std::index_sequence<Is...> is) -> bool
    {
        //! le but de la fonction est de check si tout les optional ont une valeur
        //! en gros le Is va de 0 a n-1 (n = nombre de conteneur)
        //! et pour chaque Is on recupere la valeur de l'iterateur actuel
        //! le && permet que tt le monde à une valeur, ça fait le booléen
        return ((std::get<Is>(this->_current)->has_value()) && ...);
    }

    template <class... Containers>
    template <std::size_t... Is>
    auto ZipperIterator<Containers...>::_toValue([[maybe_unused]] std::index_sequence<Is...> is) -> value_type
    {
        //! tuple_cat permet d'assembler plusieurs tuples entre un seul
        //! et c'est ce qu'on veut car pour avoir la value, il faut un tuple avec l'index
        //! un tuple avec les références des valeurs des itérateurs actuels
        return std::tuple_cat(std::make_tuple(this->_idx),
                              //! de ce que j'ai compris, std::tie permet de créer un tuple de références
                              //! un tuple de références sert à éviter de faire des copies inutiles
                              //! on re-utilise le principe de Is pour parcourir tout les itérateurs actuels
                              std::tie(std::get<Is>(this->_current)->value()...));
    }
}
