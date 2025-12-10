#pragma once
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <shared_mutex>
#include <atomic>
#include <queue>
#include <mutex>
#include "npc.hpp"
#include "factory.hpp"
#include "observer.hpp"
#include "visitor.hpp"

extern std::mutex cout_mutex;

class Game {
private:
    std::vector<std::unique_ptr<NPC>> npcs;
    std::unique_ptr<NPC_factory> factory;
    std::vector<std::shared_ptr<Observer>> observers;
    std::string log_file;

    mutable std::shared_mutex npc_mutex;
    std::atomic<bool> stop_flag{false};
    std::mutex battle_queue_mutex;
    std::queue<std::pair<NPC*, NPC*>> battle_queue; 

    void notify_observers(const std::string& message);
    void wipe_logfile();

public:
    Game(const std::string& log_filename);
    virtual ~Game() = default;

    void generate_random_npcs(size_t count = 50);
    void move_and_battle();
    void process_battles();
    void print_map() const; 
    void print_survivors() const;

    void add_NPC(const std::string& type, const std::string& name, int x, int y);
    void save_to_file(const std::string& filename) const;
    void load_from_file(const std::string& filename);
    void print_NPC() const;
    void run_battle(int range);
    void add_observer(std::shared_ptr<Observer> observer);
    size_t count_of_NPC() const noexcept;

    bool is_running() const { return !stop_flag.load(); }
    void stop() { stop_flag.store(true); }
};