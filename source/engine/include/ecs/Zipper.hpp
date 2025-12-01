/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Zipper
*/

#pragma once

#include <cstddef>
#include <tuple>
#include "ecs/ZipperIterator.hpp"

namespace engine::ecs
{
    /**
     * @brief Zips together multiple containers
     *
     * @tparam Containers Types of the containers to zip
     */
    template <class... Containers>
    class Zipper
    {
        public:
            using iterator       = ZipperIterator<Containers...>;
            using iterator_tuple = typename iterator::iterator_tuple;

            /**
             * @brief Construct a new Zipper object
             *
             * @param cs Containers to zip together
             */
            Zipper(Containers &...cs);

            /**
             * @brief Get the begin iterator
             *
             * @return iterator
             */
            auto begin(void) -> iterator;

            /**
             * @brief Get the end iterator
             *
             * @return iterator
             */
            auto end(void) -> iterator;

        private:
            /**
             * @brief Compute the minimum size among all containers
             *
             * @param cs Containers
             * @return Minimum size
             */
            static auto _computeSize(Containers &...cs) -> std::size_t;

            /**
             * @brief Compute the begin iterators for all containers
             *
             * @param cs Containers
             * @return Tuple of begin iterators
             */
            static auto _computeBegin(Containers &...cs) -> iterator_tuple;

            /**
             * @brief Compute the end iterators for all containers
             *
             * @param cs Containers
             * @return Tuple of end iterators
             */
            static auto _computeEnd(Containers &...cs) -> iterator_tuple;

            /**
             * @brief Minimum size among all containers
             */
            std::size_t _size;

            /**
             * @brief Tuple of containers
             */
            std::tuple<Containers &...> _containers;

            /**
             * @brief Tuple of begin iterators
             */
            iterator_tuple _begin;

            /**
             * @brief Tuple of end iterators
             */
            iterator_tuple _end;
    };
}

#include "ecs/Zipper.tpp"
