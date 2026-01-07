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
    packet.setSequenceId(42);
    packet.setAckId(21);
    packet.setAckBitfield(0xDEADBEEF);
    packet.setReliable(true);

    std::string payload = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    packet << payload;

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    ASSERT_EQ(packet.getOpcode(), deserialized.getOpcode());
    ASSERT_EQ(packet.getSequenceId(), deserialized.getSequenceId());
    ASSERT_EQ(packet.getAckId(), deserialized.getAckId());
    ASSERT_EQ(packet.getAckBitfield(), deserialized.getAckBitfield());
    ASSERT_EQ(packet.isReliable(), deserialized.isReliable());
    ASSERT_EQ(packet.getPayload(), deserialized.getPayload());

    std::string deserialized_payload;
    deserialized >> deserialized_payload;
    ASSERT_EQ(payload, deserialized_payload);
}

TEST(Packet, EmptyPacket)
{
    game::network::Packet packet(0x42);
    packet.setSequenceId(100);
    packet.setAckId(50);
    packet.setAckBitfield(0);
    packet.setReliable(false);

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    EXPECT_EQ(deserialized.getOpcode(), 0x42);
    EXPECT_EQ(deserialized.getSequenceId(), 100);
    EXPECT_EQ(deserialized.getAckId(), 50);
    EXPECT_EQ(deserialized.getAckBitfield(), 0);
    EXPECT_FALSE(deserialized.isReliable());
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
    float f = 3.14F;
    char c = 'Z';
    std::string s = "Hello R-Type";

    packet << i << f << c << s;

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    int res_i = 0;
    float res_f = 0.0F;
    char res_c = 0;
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

    std::string r1;
    std::string r2;
    std::string r3;
    deserialized >> r1 >> r2 >> r3;

    EXPECT_EQ(r1, s1);
    EXPECT_EQ(r2, s2);
    EXPECT_EQ(r3, s3);
}

TEST(Packet, InvalidMagic)
{
    std::vector<uint8_t> data(22, 0);
    // data[0..3] is magic, 0 is invalid
    EXPECT_THROW(game::network::Packet::deserialize(data), engine::errors::PacketError);
}

TEST(Packet, PacketTooSmall)
{
    std::vector<uint8_t> data = {0xBE, 0xBA, 0xFE, 0xCA, 0x01}; // Only 5 bytes
    try {
        game::network::Packet::deserialize(data);
        FAIL() << "Should have thrown PacketError";
    } catch (const engine::errors::PacketError& e) {
        EXPECT_STREQ(e.what(), "Network Error: Packet Error: Packet too small to contain header.");
    }
}

TEST(Packet, PayloadSizeMismatch)
{
    game::network::Packet packet(1);
    packet << 42;
    auto serialized = packet.serialize();
    
    // Corrupt the size field (bytes 18 and 19 for compressed size)
    serialized[18] = 0xFF;
    serialized[19] = 0xFF;

    EXPECT_THROW(game::network::Packet::deserialize(serialized), engine::errors::PacketError);
}

TEST(Packet, ExtractionOverflow)
{
    game::network::Packet packet(1);
    packet << 42; // contains one int (4 bytes)

    auto serialized = packet.serialize();
    auto deserialized = game::network::Packet::deserialize(serialized);

    int val = 0;
    deserialized >> val;
    
    // Attempt to extract more
    int val2 = 0;
    EXPECT_THROW(deserialized >> val2, engine::errors::PacketError);
}
