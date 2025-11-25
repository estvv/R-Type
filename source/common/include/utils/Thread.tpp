/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Thread
*/

namespace utils
{
    template <typename Function, typename... Args>
    auto Thread::start(Function &&func, Args &&... args) -> void
    {
        this->_thread = std::thread(std::forward<Function>(func), std::forward<Args>(args)...);
    }
}
