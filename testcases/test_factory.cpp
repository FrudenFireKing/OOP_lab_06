#include <gtest/gtest.h>
#include "dungeon/NPCFactory.hpp"
#include "dungeon/NPC.hpp"
#include <string>

using namespace dungeon;

TEST(FactoryTest, CreateAndSerialize) {
    auto p = NPCFactory::create(NPCType::Elf, "L", 10.5, 20.5);
    std::string csv = NPCFactory::toCSV(*p);
    EXPECT_NE(csv.find("Elf,L,10.5,20.5"), std::string::npos);
}

TEST(FactoryTest, FromCSV) {
    std::string line = "Knight,Arthur,10,10";
    auto p = NPCFactory::fromCSV(line);
    EXPECT_EQ(p->type(), NPCType::Knight);
    EXPECT_EQ(p->name(), "Arthur");
    EXPECT_DOUBLE_EQ(p->x(), 10.0);
}
