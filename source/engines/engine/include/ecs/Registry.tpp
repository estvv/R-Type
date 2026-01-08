/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registery
*/

#pragma once

#include "ecs/Registry.hpp"

namespace engine::ecs
{
    template <class Component>
    auto Registry::registerComponent(void) -> SparseArray<Component> &
    {
        //! on chope l'id du type via typeid
        auto type = std::type_index(typeid(Component));
        auto it   = this->_components.find(type);

        //! si type pas trouvé, on l'ajoute
        if (it == this->_components.end()) {
            this->_components[type] = SparseArray<Component>();

            //! on est obligé de mettre un eraseur pour chaque type de component
            //! car quand on utilise killEntity, il ne sait pas quel type de component
            //! il doit supprimer donc on stock dans un vector de fonctions des erasers
            //! pour chaque type de component et genre le erase fait référence au
            //! SparseArray<Component> et supprime l'élément à l'idx de l'entité faut
            //! regarder la fonction erase dans SparseArray
            this->_erasers.push_back([this, type](const Entity &e) -> auto {
                auto &any_arr = this->_components.at(type);
                auto &arr     = std::any_cast<SparseArray<Component> &>(any_arr);

                arr.erase(static_cast<std::size_t>(e));
            });
        }
        return std::any_cast<SparseArray<Component> &>(this->_components.at(type));
    }

    template <class Component>
    auto Registry::getComponents(void) -> SparseArray<Component> &
    {
        //! on récupère le component grâce au typeid
        //! et on le cast en SparseArray<Component> & grâce à std::any_cast
        return std::any_cast<SparseArray<Component> &>(this->_components.at(std::type_index(typeid(Component))));
    }

    template <class Component>
    auto Registry::getComponents(void) const -> const SparseArray<Component> &
    {
        return std::any_cast<const SparseArray<Component> &>(this->_components.at(std::type_index(typeid(Component))));
    }

    template <typename Component>
    auto Registry::addComponent(const Entity &to, Component &&c) -> typename SparseArray<Component>::value_type &
    {
        auto &arr = this->getComponents<Component>();

        return arr.insertAt(static_cast<std::size_t>(to), std::forward<Component>(c));
    }

    template <typename Component, typename... Params>
    auto Registry::emplaceComponent(const Entity &to, Params &&...p) -> typename SparseArray<Component>::value_type &
    {
        auto &arr = this->getComponents<Component>();

        return arr.emplaceAt(static_cast<std::size_t>(to), std::forward<Params>(p)...);
    }

    template <typename Component>
    auto Registry::removeComponent(const Entity &from) -> void
    {
        this->getComponents<Component>().erase(static_cast<std::size_t>(from));
    }

    template <class... Components, typename Function>
    auto Registry::addSystem(const Function &f, bool isGlobal) -> void
    {
        if (isGlobal) {
            this->_globalSystems.push_back([this, f]() -> auto {
                f(*this, this->getComponents<Components>()...);
            });
        } else {
            //! ici on utilise une lambda car f est elle même une fonction
            //! donc on crée une fonction lambda qui appelle f avec les bons arguments
            this->_systems.push_back([this, f]() -> auto {
                f(*this, this->getComponents<Components>()...);
            });
        }
    }

    template <class... Components, typename Function>
    auto Registry::addSystem(Function &&f, bool isGlobal) -> void
    {
        //! de même manière qu'avant mais on utilise le std::forward pour le principe
        //! de copy / move je l'ai mis dans un commentaire autre part jsplus où on a
        //! besoin du mutable car on modifie newF en l'appelant sinon il serait const
        //! par défaut dans une lambda jvous invite à regarder ça :
        //! https://stackoverflow.com/questions/5501959/why-does-c11s-lambda-require-mutable-keyword-for-capture-by-value-by-defau

        if (isGlobal) {
            this->_globalSystems.push_back([this, newF = std::forward<Function>(f)]() mutable -> auto {
                newF(*this, this->getComponents<Components>()...);
            });
        } else {
            this->_systems.push_back([this, newF = std::forward<Function>(f)]() mutable -> auto {
                newF(*this, this->getComponents<Components>()...);
            });
        }
    }

    template <typename T>
    auto Registry::entityHasComponent(engine::ecs::SparseArray<T> &components, std::size_t id) const -> bool
    {
        if (id >= components.size())
            return false;
        return components[id].has_value();
    }
}
