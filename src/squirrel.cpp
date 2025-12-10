#include "../include/squirrel.hpp"
#include "../include/visitor.hpp"

Squirrel::Squirrel(const std::string& name, int x, int y) : NPC(name, x, y) {}
std::string Squirrel::get_type() const {return "Squirrel";}
void Squirrel::accept(Visitor& visitor) {visitor.Visit(*this);}

int Squirrel::get_move_distance() const {return move_distance;}
int Squirrel::get_kill_distance() const {return kill_distance;}

bool Squirrel::can_kill(const std::string& other_type) const {
    return other_type == "Werewolf" || other_type == "Druid";
}