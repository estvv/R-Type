/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Packets
*/

namespace rtype::network
{
    template <typename Packet>
    auto empty(void) -> Packet
    {
        Packet packet;

        std::memset(&packet, 0, sizeof(Packet));
        return packet;
    }
}
