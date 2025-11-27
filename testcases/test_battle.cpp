#include <gtest/gtest.h>
#include "dungeon/Editor.hpp"
#include "dungeon/Observer.hpp"
#include <fstream>
#include <cstdio>

using namespace dungeon;

struct TestLogger : IObserver {
    std::vector<KillEvent> events;
    void onKill(const KillEvent& ev) override {
        events.push_back(ev);
    }
};

TEST(BattleTest, SimpleKill) {
    Editor e;
    auto logger = std::make_shared<TestLogger>();
    e.attachObserver(logger);
    e.addNPC(NPCType::Druid, "K1", 0, 0);
    e.addNPC(NPCType::Elf, "E1", 1, 1); // within small distance
    e.runBattle(5.0);
    auto survivors = e.list();
    // According to rules, Elf kills Druid OR Druid kills Elf? Implementation: Elf kills Druid.
    // So expect Elf survives, Knight dies -> one survivor
    ASSERT_EQ(survivors.size(), 1u);
    EXPECT_EQ(survivors.front()->type(), NPCType::Elf);
    EXPECT_EQ(logger->events.size(), 1u); // one kill recorded
}

TEST(BattleTest, MutualDeath) {
    Editor e;
    auto logger = std::make_shared<TestLogger>();
    e.attachObserver(logger);
    e.addNPC(NPCType::Knight, "K1", 0, 0);
    e.addNPC(NPCType::Druid, "D1", 0, 0); // Knight does not kill Druid and vice versa -> mutual death
    e.runBattle(1.0);
    auto survivors = e.list();
    EXPECT_EQ(survivors.size(), 0u);
    EXPECT_GE(logger->events.size(), 2u); // mutual death produces two events in implementation
}
