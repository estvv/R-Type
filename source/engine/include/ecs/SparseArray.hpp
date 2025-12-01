/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SparseArray
*/

#pragma once

#include <cstddef>
#include <optional>
#include <vector>

namespace engine::ecs
{
    /**
     * @brief Sparse array implementation
     *
     * @tparam Component
     */
    template <typename Component>
    class SparseArray
    {
        public:
            using value_type     = std::optional<Component>;
            using container_t    = std::vector<value_type>;
            using size_type      = typename container_t::size_type;
            using iterator       = typename container_t::iterator;
            using const_iterator = typename container_t::const_iterator;

            /**
             * @brief Construct a new Sparse Array object
             */
            SparseArray(void) = default;

            /**
             * @brief Destroy the Sparse Array object
             */
            ~SparseArray(void) = default;

            /**
             * @brief Construct a new Sparse Array object
             */
            SparseArray(const SparseArray &) = default;

            /**
             * @brief Construct a new Sparse Array object
             */
            SparseArray(SparseArray &&) noexcept = default;

            /**
             * @brief Copy assignment operator
             *
             * @return the assigned SparseArray
             */
            auto operator=(const SparseArray &) -> SparseArray & = default;

            /**
             * @brief Move assignment operator
             *
             * @return the assigned SparseArray
             */
            auto operator=(SparseArray &&) noexcept -> SparseArray & = default;

            /**
             * @brief Access element at index i
             *
             * @param i index
             * @return the element at index i
             */
            auto operator[](std::size_t i) -> value_type &;

            /**
             * @brief Access element at index i
             *
             * @param i index
             * @return the element at index i
             */
            auto operator[](std::size_t i) const -> const value_type &;

            /**
             * @brief Get an iterator to the beginning of the array
             *
             * @return iterator to the beginning
             */
            auto begin(void) -> iterator;

            /**
             * @brief Get a const iterator to the beginning of the array
             *
             * @return const_iterator to the beginning
             */
            [[nodiscard]] auto begin(void) const -> const_iterator;

            /**
             * @brief Get a const iterator to the beginning of the array
             *
             * @return const_iterator to the beginning
             */
            [[nodiscard]] auto cbegin(void) const -> const_iterator;

            /**
             * @brief Get an iterator to the end of the array
             *
             * @return iterator to the end
             */
            auto end(void) -> iterator;

            /**
             * @brief Get a const iterator to the end of the array
             *
             * @return const_iterator to the end
             */
            [[nodiscard]] auto end(void) const -> const_iterator;

            /**
             * @brief Get a const iterator to the end of the array
             *
             * @return const_iterator to the end
             */
            [[nodiscard]] auto cend(void) const -> const_iterator;

            /**
             * @brief Get the current size of the sparse array
             *
             * @return size_type Current size
             */
            auto size(void) const noexcept -> size_type;

            /**
             * @brief Get a reference to the element at the given position
             *
             * @param pos Position to access
             * @param c Component to insert
             * @return Reference to the inserted element
             */
            auto insertAt(size_type pos, const Component &c) -> value_type &;

            /**
             * @brief Get a reference to the element at the given position
             *
             * @param pos Position to access
             * @param c Component to insert
             * @return Reference to the inserted element
             */
            auto insertAt(size_type pos, Component &&c) -> value_type &;

            /**
             * @brief Construct the element in place at the given position
             *
             * @tparam Params Parameter types for construction
             * @param pos Position to access
             * @param p Parameters for construction
             * @return Reference to the constructed element
             */
            template <class... Params>
            auto emplaceAt(size_type pos, Params &&...p) -> value_type &;

            /**
             * @brief Erase the element at the given position
             *
             * @param pos Position to erase
             */
            auto erase(size_type pos) -> void;

        private:
            /**
             * @brief Ensure the internal storage has at least size s
             *
             * @param s Desired size
             */
            auto _ensureSize(size_type s) -> void;

            container_t _data;
    };
}

#include "ecs/SparseArray.tpp"
