#ifndef DUNGEON_OBSERVER_HPP
#define DUNGEON_OBSERVER_HPP

#include <string>
#include <memory>
#include <fstream>
#include "NPC.hpp"

namespace dungeon {

std::string to_string(NPCType t) {
    switch (t) {
        case NPCType::Knight: return "Knight";
        case NPCType::Druid: return "Druid";
        case NPCType::Elf: return "Elf";
    }
    return "Unknown";
}

struct KillEvent {
    std::string killerName;
    std::string victimName;
    NPCType killerType;
    NPCType victimType;
};

struct IObserver {
    virtual ~IObserver() = default;
    virtual void onKill(const KillEvent& ev) = 0;
};

struct ConsoleLogger : IObserver {
    void onKill(const KillEvent& ev) override;
};

struct FileLogger : IObserver {
    explicit FileLogger(std::string filename = "log.txt");
    void onKill(const KillEvent& ev) override;
private:
    std::string m_filename;
};

} // namespace dungeon

#endif // DUNGEON_OBSERVER_HPP
