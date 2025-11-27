#include "dungeon/Observer.hpp"
#include "dungeon/NPC.hpp"
#include <iostream>
#include <fstream>

namespace dungeon {

void ConsoleLogger::onKill(const KillEvent& ev) {
    std::cout << "[LOG] " << ev.killerName << " (" << to_string(ev.killerType) << ")"
              << " killed " << ev.victimName << " (" << to_string(ev.victimType) << ")\n";
}

FileLogger::FileLogger(std::string filename) : m_filename(std::move(filename)) {
    // ensure file exists
    std::ofstream ofs(m_filename, std::ios::app);
    (void)ofs;
}

void FileLogger::onKill(const KillEvent& ev) {
    std::ofstream ofs(m_filename, std::ios::app);
    if (!ofs) return;
    ofs << ev.killerName << "," << to_string(ev.killerType) << ","
        << ev.victimName << "," << to_string(ev.victimType) << "\n";
}

} // namespace dungeon
