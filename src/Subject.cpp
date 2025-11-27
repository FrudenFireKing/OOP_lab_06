#include "dungeon/Subject.hpp"

namespace dungeon {

void Subject::attach(std::shared_ptr<IObserver> o) {
    m_obs.push_back(std::move(o));
}

void Subject::detachAll() {
    m_obs.clear();
}

void Subject::notify(const KillEvent& ev) {
    for (auto& o : m_obs) {
        if (o) o->onKill(ev);
    }
}

} // namespace dungeon
