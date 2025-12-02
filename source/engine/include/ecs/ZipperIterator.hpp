/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Zipper
*/

#pragma once

#include <cstddef>
#include <iterator>
#include <tuple>
#include <utility>

namespace engine::ecs
{
    /**
     * @brief ZipperIterator is an iterator that zips together multiple containers
     *
     * @tparam Containers
     */
    template <class... Containers>
    class ZipperIterator
    {
        public:
            template <class Container>
            using iterator_t = typename Container::iterator;

            template <class Container>
            using it_reference_t = typename iterator_t<Container>::reference;

            using value_type        = std::tuple<std::size_t, typename Containers::value_type::value_type &...>;
            using reference         = value_type;
            using pointer           = void;
            using difference_type   = std::size_t;
            using iterator_category = std::input_iterator_tag;
            using iterator_tuple    = std::tuple<iterator_t<Containers>...>;

            /**
             * @brief Friend declaration for ZipperIterator
             *
             * Allows ZipperIterator to access private members of other ZipperIterators
             */
            // friend ZipperIterator<Containers ...>; //! j'ai du mettre en commentaire car warning dans compil ?

            //! en gros ici le friend permet à une instance de ZipperIterator
            //! d'accéder aux membres privés d'une autre instance de ZipperIterator
            //! utile pour les opérateurs de comparaison
            //! Exemple:
            //! ZipperIterator<ContainerA, ContainerB> it1(...);
            //! ZipperIterator<ContainerA, ContainerB> it2(...);
            //! it1 == it2; // it1 peut accéder aux membres privés de it2

            /**
             * @brief Construct a new Zipper Iterator object
             *
             * @param it_tuple Tuple of iterators for each container
             * @param max Maximum number of iterations
             */
            ZipperIterator(const iterator_tuple &it_tuple, std::size_t max);

            /**
             * @brief Destroy the Zipper Iterator object
             */
            ~ZipperIterator(void) = default;

            /**
             * @brief Construct a new Zipper Iterator object
             *
             * @param z Another ZipperIterator to copy from
             */
            ZipperIterator(const ZipperIterator &z);

            /**
             * @brief Move constructor
             *
             * @param z Another ZipperIterator to move from
             */
            ZipperIterator(ZipperIterator &&z) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param z Another ZipperIterator to assign from
             * @return ZipperIterator&
             */
            auto operator=(const ZipperIterator &z) -> ZipperIterator &;

            /**
             * @brief Move assignment operator
             *
             * @param z Another ZipperIterator to move assign from
             * @return ZipperIterator&
             */
            auto operator=(ZipperIterator &&z) noexcept -> ZipperIterator & = default;

            //! Nouvelle fonction, celle pour indexer l'itérateur à une position donnée
            /**
             * @brief Construct a new Zipper Iterator object (pour end())
             *
             * @param it_tuple Tuple of iterators for each container
             * @param max Maximum number of iterations
             * @param idx Starting index
             */
            ZipperIterator(const iterator_tuple &it_tuple, std::size_t max, std::size_t idx);

            /**
             * @brief Pre-increment operator
             *
             * @return ZipperIterator &
             */
            auto operator++(void) -> ZipperIterator &;

            //! Attention, le sujet s'est trompé ici
            //! pour le préfixe (++var), il faut retourner une référence
            //! et pour le postfixe (var++), une valeur

            /**
             * @brief Post-increment operator
             *
             * @return ZipperIterator
             */
            auto operator++(int) -> ZipperIterator;

            /**
             * @brief Dereference operator
             *
             * @return Current value
             */
            auto operator*(void) -> value_type;

            /**
             * @brief Arrow operator
             *
             * @return Current value
             */
            auto operator->(void) -> value_type;

            /**
             * @brief Compare two ZipperIterators for equality
             *
             * @param lhs
             * @param rhs
             * @return true if equal
             * @return false otherwise
             */
            friend auto operator==(const ZipperIterator &lhs, const ZipperIterator &rhs) -> bool
            {
                return lhs._idx == rhs._idx; //! obliger de mettre le code ici car friend
            }

            /**
             * @brief Compare two ZipperIterators for equality
             *
             * @param lhs
             * @param rhs
             * @return true if equal
             * @return false otherwise
             */
            friend auto operator!=(const ZipperIterator &lhs, const ZipperIterator &rhs) -> bool
            {
                return !(lhs == rhs); //! obliger de mettre le code ici car friend
            }

        private:
            /**
             * @brief Increment all iterators
             *
             * @tparam Is Index sequence for unpacking
             */
            template <std::size_t... Is>
            auto _incrAll(std::index_sequence<Is...> is) -> void;

            /**
             * @brief Check if all iterators are set
             *
             * @tparam Is Index sequence for unpacking
             *
             * @return true if all iterators are set
             * @return false otherwise
             */
            template <std::size_t... Is>
            auto _allSet(std::index_sequence<Is...> is) -> bool;

            /**
             * @brief Convert the current state to a value_type
             *
             * @tparam Is Index sequence for unpacking
             * @return value_type Current value
             */
            template <std::size_t... Is>
            auto _toValue(std::index_sequence<Is...> is) -> value_type;

            /**
             * @brief Current iterators for each container
             */
            iterator_tuple _current;

            /**
             * @brief Maximum number of iterations
             */
            std::size_t _max;

            /**
             * @brief Current iteration index
             */
            std::size_t _idx;

            /**
             * @brief Index sequence for unpacking container types
             */
            // NOLINTNEXTLINE(readability-identifier-naming)
            static constexpr std::index_sequence_for<Containers...> _seq{};
    };
}

#include "ecs/ZipperIterator.tpp"
