#include <gtest/gtest.h>
#include "dungeon/Editor.hpp"
#include <fstream>
#include <cstdio>

using namespace dungeon;

TEST(EditorTest, AddAndUnique) {
    Editor ed;
    ed.addNPC(NPCType::Druid, "D1", 10, 10);
    EXPECT_THROW(ed.addNPC(NPCType::Druid, "D1", 20, 20), std::runtime_error); // same type & name
    // same name different type is allowed
    EXPECT_NO_THROW(ed.addNPC(NPCType::Elf, "D1", 5, 5));
}

TEST(EditorTest, SaveLoad) {
    Editor ed;
    ed.addNPC(NPCType::Knight, "K", 1, 1);
    ed.addNPC(NPCType::Elf, "E", 2, 2);
    std::string fname = "test_save.csv";
    ed.saveToFile(fname);

    Editor ed2;
    ed2.loadFromFile(fname);
    auto l = ed2.list();
    EXPECT_EQ(l.size(), 2u);
    // cleanup
    std::remove(fname.c_str());
}
