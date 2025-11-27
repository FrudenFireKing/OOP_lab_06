#ifndef DUNGEON_BATTLE_VISITOR_HPP
#define DUNGEON_BATTLE_VISITOR_HPP

#include "NPC.hpp"
#include "Subject.hpp"
#include <vector>
#include <memory>

namespace dungeon {

// Visitor-like class conducting battles among NPCs
class BattleVisitor {
public:
    BattleVisitor(double distance, Subject& subject);
    // takes a vector of NPC shared_ptrs, returns survivors vector
    std::vector<std::shared_ptr<NPC>> conduct(std::vector<std::shared_ptr<NPC>> npcs);

private:
    double m_distance;
    Subject& m_subject;

    bool kills(NPCType a, NPCType b) const noexcept;
    void resolve(std::vector<std::shared_ptr<NPC>>& npcs, size_t i, size_t j);
};

} // namespace dungeon

#endif // DUNGEON_BATTLE_VISITOR_HPP
