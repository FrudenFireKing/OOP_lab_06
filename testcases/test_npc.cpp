#include <gtest/gtest.h>
#include "dungeon/NPC.hpp"

using namespace dungeon;

TEST(NPCTest, CreateAndDistance) {
    NPC a(NPCType::Knight, "A", 0.0, 0.0);
    NPC b(NPCType::Elf, "B", 3.0, 4.0);
    EXPECT_DOUBLE_EQ(a.distanceTo(b), 5.0);
    EXPECT_EQ(a.type(), NPCType::Knight);
    EXPECT_EQ(b.name(), "B");
}

TEST(NPCTest, OutOfRangeCoords) {
    EXPECT_THROW(NPC(NPCType::Druid, "bad", -1.0, 0.0), std::out_of_range);
    EXPECT_THROW(NPC(NPCType::Druid, "bad", 0.0, 501.0), std::out_of_range);
}
