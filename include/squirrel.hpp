#pragma once
#include "npc.hpp"

class Squirrel: public NPC {
    private:
        int move_distance = 5;
        int kill_distance = 5;

    public: 
        Squirrel(const std::string& name, int x, int y);

        std::string get_type() const override;
        void accept(Visitor& visitor) override;

        int get_move_distance() const override; 
        int get_kill_distance() const override;

        bool can_kill(const std::string& other_type) const override;
};