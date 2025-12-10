#pragma once
#include <string>

#define MAP_SIZE 100

class Visitor;

class NPC {
    protected:
        std::string name;
        int x, y;
        bool alive = true;
    
    public:
        NPC(const std::string& name, int x, int y);
        virtual ~NPC() = default;

        const std::string& get_name() const;
        int get_x() const;
        int get_y() const;
        virtual std::string get_type() const = 0;
        virtual int get_move_distance() const = 0;
        virtual int get_kill_distance() const = 0;
        virtual bool can_kill(const std::string& other_type) const = 0;

        void move(int dx, int dy);
        bool is_alive() const;
        void kill();

        virtual void accept(Visitor& visitor) = 0;
};