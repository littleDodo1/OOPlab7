#include "../include/druid.hpp"
#include "../include/visitor.hpp"

Druid::Druid(const std::string& name, int x, int y) : NPC(name, x, y) {}
std::string Druid::get_type() const {return "Druid";}
void Druid::accept(Visitor& visitor) {visitor.Visit(*this);}

int Druid::get_move_distance() const {return move_distance;}
int Druid::get_kill_distance() const {return kill_distance;}

bool Druid::can_kill(const std::string& /*other_type*/) const {
    return false;
}