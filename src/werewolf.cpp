#include "../include/werewolf.hpp"
#include "../include/visitor.hpp"

Werewolf::Werewolf(const std::string& name, int x, int y) : NPC(name, x, y) {}
std::string Werewolf::get_type() const {return "Werewolf";}
void Werewolf::accept(Visitor& visitor) {visitor.Visit(*this);}

int Werewolf::get_move_distance() const {return move_distance;}
int Werewolf::get_kill_distance() const {return kill_distance;}

bool Werewolf::can_kill(const std::string& other_type) const {
    return other_type == "Druid";
}