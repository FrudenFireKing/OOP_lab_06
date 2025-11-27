#include "dungeon/NPCFactory.hpp"
#include "dungeon/NPC.hpp"
#include <sstream>
#include <stdexcept>

namespace dungeon {

std::shared_ptr<NPC> NPCFactory::create(NPCType type, const std::string& name, double x, double y) {
    return std::make_shared<NPC>(type, name, x, y);
}

std::shared_ptr<NPC> NPCFactory::fromCSV(const std::string& line) {
    std::stringstream ss(line);
    std::string typeS, name, xs, ys;
    if (!std::getline(ss, typeS, ',')) throw std::runtime_error("Bad CSV: " + line);
    if (!std::getline(ss, name, ',')) throw std::runtime_error("Bad CSV: " + line);
    if (!std::getline(ss, xs, ',')) throw std::runtime_error("Bad CSV: " + line);
    if (!std::getline(ss, ys, ',')) throw std::runtime_error("Bad CSV: " + line);
    NPCType t;
    if (typeS == "Knight") t = NPCType::Knight;
    else if (typeS == "Druid") t = NPCType::Druid;
    else if (typeS == "Elf") t = NPCType::Elf;
    else throw std::runtime_error("Unknown type: " + typeS);
    double x = std::stod(xs);
    double y = std::stod(ys);
    return create(t, name, x, y);
}

std::string NPCFactory::toCSV(const NPC& npc) {
    std::ostringstream os;
    os << to_string(npc.type()) << "," << npc.name() << "," << npc.x() << "," << npc.y();
    return os.str();
}

} // namespace dungeon
