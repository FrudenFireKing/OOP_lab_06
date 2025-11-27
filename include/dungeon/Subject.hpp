#ifndef DUNGEON_SUBJECT_HPP
#define DUNGEON_SUBJECT_HPP

#include "Observer.hpp"
#include <vector>
#include <memory>

namespace dungeon {

class Subject {
public:
    void attach(std::shared_ptr<IObserver> o);
    void detachAll();
    void publish(const KillEvent& ev) { notify(ev); }
protected:
    void notify(const KillEvent& ev);
private:
    std::vector<std::shared_ptr<IObserver>> m_obs;
};

} // namespace dungeon

#endif // DUNGEON_SUBJECT_HPP
