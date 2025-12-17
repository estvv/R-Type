/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Thread
*/

namespace engine::utils
{
    template <typename Function, typename... Args>
    auto Thread::start(Function &&func, Args &&...args) -> void
    {
        this->_thread = std::thread(std::forward<Function>(func), std::forward<Args>(args)...);
    }
}
