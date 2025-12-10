#include "../include/visitor.hpp"
#include "../include/druid.hpp"
#include "../include/squirrel.hpp"
#include "../include/werewolf.hpp"

Concrete_visitor_battle::Concrete_visitor_battle(int range): range(range) {}

void Concrete_visitor_battle::Visit(Squirrel& squirrel) {
    for(auto& opponent : opponents) {
        if (opponent != &squirrel && (opponent->get_type() == "Werewolf" || opponent->get_type() == "Druid") && in_range(squirrel, *opponent)) {
            killed.push_back(opponent);
        }
    }
}

void Concrete_visitor_battle::Visit(Werewolf& werewolf) {
    for(auto& opponent : opponents) {
        if (opponent != &werewolf && opponent->get_type() == "Druid" && in_range(werewolf, *opponent)) {
            killed.push_back(opponent);
        }
    }
}

void Concrete_visitor_battle::Visit(Druid&) {}

void Concrete_visitor_battle::see_opponents(const std::vector<NPC*>& npcs) {opponents = npcs;}

std::vector<NPC*> Concrete_visitor_battle::get_killed() const {return killed;}

bool Concrete_visitor_battle::in_range(const NPC& npc_1, const NPC& npc_2) const {
    int dx = npc_1.get_x() - npc_2.get_x();
    int dy = npc_1.get_y() - npc_2.get_y();

    return dx * dx + dy * dy <= range * range;
}