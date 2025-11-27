#include "dungeon/NPC.hpp"
#include <stdexcept>

namespace dungeon {

inline std::string typeToStr(NPCType t) {
    switch (t) {
        case NPCType::Knight: return "Knight";
        case NPCType::Druid:  return "Druid";
        case NPCType::Elf:    return "Elf";
    }
    return "Unknown";
}

inline NPCType strToType(const std::string& s) {
    if (s == "Knight") return NPCType::Knight;
    if (s == "Druid") return NPCType::Druid;
    if (s == "Elf") return NPCType::Elf;
    throw std::invalid_argument("Unknown NPC type: " + s);
}

std::string to_string(NPCType t) {
    return typeToStr(t);
}

NPC::NPC(NPCType type, std::string name, double x, double y)
    : m_type(type), m_name(std::move(name)), m_x(x), m_y(y), m_dead(false)
{
    if (m_x < 0 || m_x > 500 || m_y < 0 || m_y > 500) {
        throw std::out_of_range("Coordinates must be within [0,500]");
    }
}

NPCType NPC::type() const noexcept { return m_type; }
const std::string& NPC::name() const noexcept { return m_name; }
double NPC::x() const noexcept { return m_x; }
double NPC::y() const noexcept { return m_y; }

double NPC::distanceTo(const NPC& other) const noexcept {
    double dx = m_x - other.m_x;
    double dy = m_y - other.m_y;
    return std::sqrt(dx*dx + dy*dy);
}

void NPC::markDead() { m_dead = true; }
bool NPC::isDead() const noexcept { return m_dead; }

} // namespace dungeon
