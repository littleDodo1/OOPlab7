#include "../include/npc.hpp"

NPC::NPC(const std::string& name, int x, int y) : name(name), x(x), y(y) {}
const std::string& NPC::get_name() const {return name;};

int NPC::get_x() const {return x;}

int NPC::get_y() const {return y;}

bool NPC::is_alive() const {return alive;}

void NPC::move(int dx, int dy) {
    int new_x = x + dx;
    int new_y = y + dy; 

    x = std::max(0, std::min(new_x, MAP_SIZE));
    y = std::max(0, std::min(new_y, MAP_SIZE));
}

void NPC::kill() {
    alive = false;
}