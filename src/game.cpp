#include "../include/game.hpp"
#include <cstdlib>   
#include <ctime>     
#include <cmath>
#include <set>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <queue>

extern std::mutex cout_mutex;

void Game::notify_observers(const std::string& message) {
    for(auto& obs : observers) {
        obs->update(message);
    }
}

void Game::wipe_logfile() {
    std::ofstream log_f(log_file, std::ofstream::out | std::ofstream::trunc);

    if (!log_f.is_open()) {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cerr << "Не удалось очистить файл\n";
    }
}

Game::Game(const std::string& log_file): factory(std::make_unique<concrete_NPC_factory>()), log_file(log_file) {
    wipe_logfile();
}

void Game::add_NPC(const std::string& type, const std::string& name, int x, int y) {
    if(x < 0 || x > MAP_SIZE|| y < 0 || y > MAP_SIZE) {throw std::invalid_argument("Некорректные координаты");}
    npcs.push_back(factory->create_NPC(type, name, x, y));
}

void Game::save_to_file(const std::string& filename) const {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cerr << "Не удалось сохранить в файл\n";
        return;
    }
    
    std::shared_lock<std::shared_mutex> lock(npc_mutex);
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            file << npc->get_type() << " " << npc->get_name()
                << " " << npc->get_x() << " " << npc->get_y() << '\n';
        }
    }
}

void Game::load_from_file(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cerr << "Не удалось загрузить файл\n";
        return;
    }

    std::lock_guard<std::shared_mutex> lock(npc_mutex);
    npcs.clear();
    std::string line;

    while (std::getline(file, line)) {
        npcs.push_back(factory->load_NPC(line));
    }
}

void Game::print_NPC() const {
    std::shared_lock<std::shared_mutex> lock(npc_mutex);
    std::lock_guard<std::mutex> cout_lock(cout_mutex);

    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            std::cout << npc->get_type() << " " << npc->get_name()
                << " at (" << npc->get_x() << ", " << npc->get_y() << ")\n";
        }
    }
}

// void Game::run_battle(int range) {
//     Concrete_visitor_battle visitor(range); 
//     std::vector<NPC*> npc_ptrs;

//     for (auto& npc : npcs) { 
//         npc_ptrs.push_back(npc.get());
//     }

//     visitor.see_opponents(npc_ptrs);

//     for (auto& npc : npcs) {
//         npc->accept(visitor);
//     }

//     auto killed = visitor.get_killed();
//     std::set<NPC*> unique_killed(killed.begin(), killed.end());
//     std::vector<NPC*> killed_NPC(unique_killed.begin(), unique_killed.end());

//     for (auto killed_npc : killed_NPC) {
//         std::string message = killed_npc->get_type() + " " + killed_npc->get_name() + " был убит";
//         notify_observers(message);
//     }

//     for (auto it = npcs.begin(); it != npcs.end();) {
//         if (std::find(killed_NPC.begin(), killed_NPC.end(), it->get()) != killed_NPC.end()) {
//             it = npcs.erase(it);
//         } else {
//             ++it; 
//         }
//     }
// }

void Game::add_observer(std::shared_ptr<Observer> observer) { 
    observers.push_back(observer);
}

size_t Game::count_of_NPC() const noexcept {
    return npcs.size();
}

void Game::generate_random_npcs(size_t count) {
    for (size_t i = 0; i < count; ++i) {
        int type_idx = rand() % 3;
        std::string type = (type_idx == 0) ? "Squirrel" : (type_idx == 1) ? "Werewolf" : "Druid";
        std::string name = type + "_" + std::to_string(i + 1);
        int x = rand() % (MAP_SIZE + 1);
        int y = rand() % (MAP_SIZE + 1);
        add_NPC(type, name, x, y);
    }
}

void Game::move_and_battle() {

    std::shared_lock<std::shared_mutex> move_lock(npc_mutex);
    for (auto& npc : npcs) {
        if (!npc->is_alive()) continue;
        int d = npc->get_move_distance();
        int dx = (rand() % (2 * d + 1)) - d; 
        int dy = (rand() % (2 * d + 1)) - d;
        npc->move(dx, dy);
    }

    std::vector<std::pair<NPC*, NPC*>> battles;
    std::shared_lock<std::shared_mutex> detect_lock(npc_mutex);
    for (size_t i = 0; i < npcs.size(); ++i) {
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            auto& a = npcs[i];
            auto& b = npcs[j];
            if (!a->is_alive() || !b->is_alive()) continue;

            int dx = a->get_x() - b->get_x();
            int dy = a->get_y() - b->get_y();
            int dist_sq = dx * dx + dy * dy;

            if (dist_sq <= a->get_kill_distance() * a->get_kill_distance() &&
                a->can_kill(b->get_type())) {
                battles.emplace_back(a.get(), b.get());
            }
            if (dist_sq <= b->get_kill_distance() * b->get_kill_distance() &&
                b->can_kill(a->get_type())) {
                battles.emplace_back(b.get(), a.get());
            }
        }
    }

    std::lock_guard<std::mutex> qlock(battle_queue_mutex);
    for (auto& p : battles) {
        battle_queue.push(p);
    }
}

void Game::process_battles() {
    std::queue<std::pair<NPC*, NPC*>> local;

    std::lock_guard<std::mutex> lock(battle_queue_mutex);
    local = std::move(battle_queue);


    while (!local.empty()) {
        auto [attacker, victim] = local.front();
        local.pop();

        bool both_alive;
        {
            std::shared_lock<std::shared_mutex> lock(npc_mutex);
            both_alive = attacker->is_alive() && victim->is_alive();
        }

        if (!both_alive) continue;

        int attack = 1 + rand() % 6;
        int defense = 1 + rand() % 6;

        if (attack > defense) {
            std::shared_lock<std::shared_mutex> lock(npc_mutex);
            victim->kill();

            std::string msg = victim->get_type() + " " + victim->get_name() +
                              " убит " + attacker->get_type() + " " + attacker->get_name();
            notify_observers(msg);
        }
    }
}

void Game::print_map() const {
    std::vector<std::vector<char>> map(MAP_SIZE + 1, std::vector<char>(MAP_SIZE + 1, '.'));

    std::shared_lock<std::shared_mutex> npc_lock(npc_mutex);
    for (const auto& npc : npcs) {
        if (!npc->is_alive()) continue;
        int x = npc->get_x();
        int y = npc->get_y();
        char c = '.';
        if (npc->get_type() == "Squirrel") c = 'b';
        else if (npc->get_type() == "Druid") c = 'd';
        else if (npc->get_type() == "Werewolf") c = 'W';
        map[y][x] = c;
    }

    std::lock_guard<std::mutex> cout_lock(cout_mutex);
    std::cout << "\n    КАРТА (" << (MAP_SIZE + 1) << "x" << (MAP_SIZE + 1) << ")\n";
    for (int y = 0; y <= MAP_SIZE; ++y) {
        for (int x = 0; x <= MAP_SIZE; ++x) {
            std::cout << map[y][x];
        }
        std::cout << '\n';
    }

}

void Game::print_survivors() const {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << "\n    ВЫЖИВШИЕ ЧЕРЕЗ 30 СЕКУНД\n";
    std::shared_lock<std::shared_mutex> lock2(npc_mutex);
    for (const auto& npc : npcs) {
        if (npc->is_alive()) {
            std::cout << npc->get_type() << " " << npc->get_name()
                      << " (" << npc->get_x() << ", " << npc->get_y() << ")\n";
        }
    }
}