add_library(dungeon_core
    NPC.cpp
    NPCFactory.cpp
    Observer.cpp
    Subject.cpp
    BattleVisitor.cpp
    Editor.cpp
)

target_include_directories(dungeon_core PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_compile_features(dungeon_core PUBLIC cxx_std_17)
