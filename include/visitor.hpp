#pragma once
#include <vector>
#include <cmath>
#include "npc.hpp"

class Squirrel;
class Werewolf;
class Druid;

class Visitor {
public:
    virtual ~Visitor() = default;

    virtual void Visit(Squirrel& squirrel) = 0;
    virtual void Visit(Werewolf& werewolf) = 0;
    virtual void Visit(Druid& druid) = 0;

};

class Concrete_visitor_battle: public Visitor {
private:
    int range;
    std::vector<NPC*> opponents;
    std::vector<NPC*> killed;

public:
    Concrete_visitor_battle(int range);

    void Visit(Squirrel& squirrel) override;
    void Visit(Werewolf& Werewolf) override;
    void Visit(Druid& druid) override;

    void see_opponents(const std::vector<NPC*>& npcs);
    std::vector<NPC*> get_killed() const;

    bool in_range(const NPC& npc_1, const NPC& npc_2) const;
};