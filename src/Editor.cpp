#include "dungeon/Editor.hpp"
#include "dungeon/NPCFactory.hpp"
#include "dungeon/BattleVisitor.hpp"
#include <fstream>
#include <stdexcept>
#include <algorithm>

namespace dungeon {

Editor::Editor() = default;

void Editor::attachObserver(std::shared_ptr<IObserver> obs) {
    m_subject.attach(std::move(obs));
}

void Editor::detachObservers() {
    m_subject.detachAll();
}

bool Editor::nameUnique(NPCType t, const std::string& name) const {
    for (const auto& p : m_npcs) {
        if (p->type() == t && p->name() == name) return false;
    }
    return true;
}

void Editor::addNPC(NPCType type, const std::string& name, double x, double y) {
    if (!nameUnique(type, name)) {
        throw std::runtime_error("Name not unique for this type");
    }
    auto p = NPCFactory::create(type, name, x, y);
    m_npcs.push_back(std::move(p));
}

std::vector<std::shared_ptr<NPC>> Editor::list() const {
    return m_npcs;
}

void Editor::saveToFile(const std::string& filename) const {
    std::ofstream ofs(filename);
    if (!ofs) throw std::runtime_error("Cannot open file for writing");
    for (const auto& p : m_npcs) {
        ofs << NPCFactory::toCSV(*p) << "\n";
    }
}

void Editor::loadFromFile(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs) throw std::runtime_error("Cannot open file for reading");
    std::vector<std::shared_ptr<NPC>> newList;
    std::string line;
    while (std::getline(ifs, line)) {
        if (line.empty()) continue;
        try {
            auto p = NPCFactory::fromCSV(line);
            // check uniqueness within loaded
            bool ok = true;
            for (auto& q : newList) {
                if (q->type() == p->type() && q->name() == p->name()) {
                    ok = false; break;
                }
            }
            if (ok) newList.push_back(std::move(p));
        } catch (...) {
            // skip bad lines
        }
    }
    m_npcs = std::move(newList);
}

void Editor::runBattle(double distance) {
    BattleVisitor bv(distance, m_subject);
    m_npcs = bv.conduct(std::move(m_npcs));
}

} // namespace dungeon
