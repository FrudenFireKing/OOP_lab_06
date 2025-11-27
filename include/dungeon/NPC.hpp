#ifndef DUNGEON_NPC_HPP
#define DUNGEON_NPC_HPP

#include <string>
#include <cmath>

namespace dungeon {

enum class NPCType { Knight, Druid, Elf };

inline std::string to_string(NPCType t);

class NPC {
public:
    NPC(NPCType type, std::string name, double x, double y);
    NPCType type() const noexcept;
    const std::string& name() const noexcept;
    double x() const noexcept;
    double y() const noexcept;
    double distanceTo(const NPC& other) const noexcept;

    // mark dead (used by battle logic)
    void markDead();
    bool isDead() const noexcept;

private:
    NPCType m_type;
    std::string m_name;
    double m_x;
    double m_y;
    bool m_dead;
};

} // namespace dungeon

#endif // DUNGEON_NPC_HPP
