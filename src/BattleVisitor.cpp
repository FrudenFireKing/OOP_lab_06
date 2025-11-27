#include "dungeon/BattleVisitor.hpp"
#include <algorithm>

namespace dungeon {

BattleVisitor::BattleVisitor(double distance, Subject& subject)
    : m_distance(distance), m_subject(subject) {}

std::vector<std::shared_ptr<NPC>> BattleVisitor::conduct(std::vector<std::shared_ptr<NPC>> npcs) {
    bool progress = true;
    while (progress) {
        progress = false;
        size_t n = npcs.size();
        size_t ai = n, bi = n;
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = i + 1; j < n; ++j) {
                if (npcs[i]->distanceTo(*npcs[j]) <= m_distance) {
                    ai = i; bi = j;
                    break;
                }
            }
            if (ai != n) break;
        }
        if (ai == n) break;
        progress = true;
        resolve(npcs, ai, bi);
        // erase marked dead
        npcs.erase(std::remove_if(npcs.begin(), npcs.end(),
            [](const std::shared_ptr<NPC>& p){ return p->isDead(); }), npcs.end());
    }
    return npcs;
}

bool BattleVisitor::kills(NPCType a, NPCType b) const noexcept {
    if (a == NPCType::Knight && b == NPCType::Elf) return true;
    if (a == NPCType::Elf && b == NPCType::Knight) return true;
    if (a == NPCType::Elf && b == NPCType::Druid) return true;
    if (a == NPCType::Druid && b == NPCType::Druid) return true;
    return false;
}

void BattleVisitor::resolve(std::vector<std::shared_ptr<NPC>>& npcs, size_t i, size_t j) {
    auto A = npcs[i];
    auto B = npcs[j];
    bool A_kills_B = kills(A->type(), B->type());
    bool B_kills_A = kills(B->type(), A->type());

    if (A_kills_B && !B_kills_A) {
        KillEvent ev{A->name(), B->name(), A->type(), B->type()};
        m_subject.publish(ev);
        B->markDead();
    } else if (B_kills_A && !A_kills_B) {
        KillEvent ev{B->name(), A->name(), B->type(), A->type()};
        m_subject.publish(ev);
        A->markDead();
    } else if (A_kills_B && B_kills_A) {
        KillEvent ev1{A->name(), B->name(), A->type(), B->type()};
        KillEvent ev2{B->name(), A->name(), B->type(), A->type()};
        m_subject.publish(ev1);
        m_subject.publish(ev2);
        A->markDead();
        B->markDead();
    } else {
        // mutual death
        KillEvent ev1{A->name() + " (mutual)", B->name(), A->type(), B->type()};
        KillEvent ev2{B->name() + " (mutual)", A->name(), B->type(), A->type()};
        m_subject.publish(ev1);
        m_subject.publish(ev2);
        A->markDead();
        B->markDead();
    }
}

} // namespace dungeon
