/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PacketTest
*/

#include <gtest/gtest.h>

#include "network/Packet.hpp"

TEST(Packet, SerializeDeserialize)
{
    game::network::Packet packet(1);
    std::string payload = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                          "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                          "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                          "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                          "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                          "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    packet << payload;

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    ASSERT_EQ(packet.getOpcode(), deserialized.getOpcode());
    ASSERT_EQ(packet.getPayload(), deserialized.getPayload());

    std::string deserialized_payload;
    deserialized >> deserialized_payload;
    ASSERT_EQ(payload, deserialized_payload);
}

TEST(Packet, EmptyPacket)
{
    game::network::Packet packet(0x42);
    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    EXPECT_EQ(deserialized.getOpcode(), 0x42);
    EXPECT_TRUE(deserialized.getPayload().empty());
}

TEST(Packet, SmallUncompressible)
{
    game::network::Packet packet(0x05);
    packet << static_cast<uint32_t>(123456);

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    uint32_t value = 0;
    deserialized >> value;
    EXPECT_EQ(value, 123456);
}

TEST(Packet, MixedData)
{
    game::network::Packet packet(0x10);
    int i = 42;
    float f = 3.14f;
    char c = 'Z';
    std::string s = "Hello R-Type";

    packet << i << f << c << s;

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    int res_i;
    float res_f;
    char res_c;
    std::string res_s;

    deserialized >> res_i >> res_f >> res_c >> res_s;

    EXPECT_EQ(res_i, i);
    EXPECT_FLOAT_EQ(res_f, f);
    EXPECT_EQ(res_c, c);
    EXPECT_EQ(res_s, s);
}

TEST(Packet, MultipleStrings)
{
    game::network::Packet packet(0x20);
    std::string s1 = "First";
    std::string s2 = "Second";
    std::string s3 = "Third and long string";

    packet << s1 << s2 << s3;

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    std::string r1, r2, r3;
    deserialized >> r1 >> r2 >> r3;

    EXPECT_EQ(r1, s1);
    EXPECT_EQ(r2, s2);
    EXPECT_EQ(r3, s3);
}

TEST(Packet, InvalidMagic)
{
    std::vector<uint8_t> data(10, 0);
    // data[0..3] is magic, 0 is invalid
    EXPECT_THROW(game::network::Packet::deserialize(data), engine::errors::PacketError);
}

TEST(Packet, PacketTooSmall)
{
    std::vector<uint8_t> data = {0xBE, 0xBA, 0xFE, 0xCA, 0x01}; // Only 5 bytes
    EXPECT_THROW(game::network::Packet::deserialize(data), engine::errors::PacketError);
}

TEST(Packet, PayloadSizeMismatch)
{
    game::network::Packet packet(1);
    packet << 42;
    auto serialized = packet.serialize();
    
    // Corrupt the size field (bytes 5 and 6)
    serialized[5] = 0xFF;
    serialized[6] = 0xFF;

    EXPECT_THROW(game::network::Packet::deserialize(serialized), engine::errors::PacketError);
}

TEST(Packet, ExtractionOverflow)
{
    game::network::Packet packet(1);
    packet << 42; // contains one int (4 bytes)

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    int val;
    deserialized >> val;
    
    // Attempt to extract more
    int val2;
    EXPECT_THROW(deserialized >> val2, engine::errors::PacketError);
}
