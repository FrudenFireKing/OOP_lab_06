#ifndef DUNGEON_EDITOR_HPP
#define DUNGEON_EDITOR_HPP

#include "NPC.hpp"
#include "Subject.hpp"
#include <vector>
#include <memory>
#include <string>

namespace dungeon {

class Editor {
public:
    Editor();

    // observers
    void attachObserver(std::shared_ptr<IObserver> obs);
    void detachObservers();

    // add NPC (name must be unique for this type)
    void addNPC(NPCType type, const std::string& name, double x, double y);

    // list
    std::vector<std::shared_ptr<NPC>> list() const;

    // file IO
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // battle
    void runBattle(double distance);

private:
    std::vector<std::shared_ptr<NPC>> m_npcs;
    Subject m_subject;

    bool nameUnique(NPCType t, const std::string& name) const;
};

} // namespace dungeon

#endif // DUNGEON_EDITOR_HPP
