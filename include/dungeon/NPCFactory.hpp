#ifndef NPC_FACTORY_HPP
#define NPC_FACTORY_HPP

#include "NPC.hpp"
#include <memory>
#include <string>

namespace dungeon {

struct NPCFactory {
    // create validates coordinates (0..500)
    static std::shared_ptr<NPC> create(NPCType type, const std::string& name, double x, double y);

    // csv line: Type,Name,X,Y  (no quoting)
    static std::shared_ptr<NPC> fromCSV(const std::string& line);

    // serialize to CSV
    static std::string toCSV(const NPC& npc);
};

} // namespace dungeon

#endif // DUNGEON_NPC_FACTORY_HPP
