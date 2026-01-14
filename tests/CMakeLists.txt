cmake_minimum_required(VERSION 3.10)

project(rtype-tests CXX)

find_package(GTest CONFIG REQUIRED)

include_directories(
    ${CMAKE_SOURCE_DIR}/source/engines/engine/include
    ${CMAKE_SOURCE_DIR}/source/engines/game/include
    ${CMAKE_SOURCE_DIR}/source/engines/graphic/include
    ${CMAKE_SOURCE_DIR}/source/rtype/rtype/include
)

enable_testing()

add_executable(engine_tests
    engine/RegistryTest.cpp
    engine/SparseArrayTest.cpp
    engine/EntityTest.cpp
)

target_link_libraries(engine_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    engine
)

add_test(NAME EngineTests COMMAND engine_tests)

add_executable(game_tests
    game/PacketTest.cpp
    game/NetworkDataTest.cpp
)

target_link_libraries(game_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    game
)

add_test(NAME GameTests COMMAND game_tests)

add_executable(rtype_tests
    rtype/ComponentsTest.cpp
    rtype/EventsTest.cpp
    rtype/PackUnpackTest.cpp
)

target_link_libraries(rtype_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    rtype
    game
    engine
)

add_test(NAME rtype-tests COMMAND rtype_tests)

add_executable(all_tests
    engine/RegistryTest.cpp
    engine/SparseArrayTest.cpp
    engine/EntityTest.cpp
    game/PacketTest.cpp
    game/NetworkDataTest.cpp
    rtype/ComponentsTest.cpp
    rtype/EventsTest.cpp
    rtype/PackUnpackTest.cpp
)

target_link_libraries(all_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    engine
    game
    rtype
)

add_test(NAME AllTests COMMAND all_tests)

find_package(SQLite3 REQUIRED)

include_directories(
    ${CMAKE_SOURCE_DIR}/source/rtype/server/include
)

add_executable(server_tests
    server/ServerDatabaseTest.cpp
    ${CMAKE_SOURCE_DIR}/source/rtype/server/source/managers/ServerDatabase.cpp
    ${CMAKE_SOURCE_DIR}/source/rtype/server/source/managers/ADatabase.cpp
)

target_link_libraries(server_tests
    PRIVATE
    GTest::gtest
    GTest::gtest_main
    SQLite::SQLite3
    engine
)

add_test(NAME ServerTests COMMAND server_tests)
