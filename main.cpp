#include "include/game.hpp"
#include "include/observer.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib> 
#include <ctime>    

std::mutex cout_mutex;

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    std::cout << "Запуск асинхронной игры (лаб. №7)...\n";
    const std::string log_file = "battle_log.txt";
    Game game(log_file);

    game.add_observer(std::make_shared<Console_observer>());
    game.add_observer(std::make_shared<File_observer>(log_file));

    game.generate_random_npcs(50);
    std::cout << "Создано 50 NPC в случайных позициях.\n";

    std::thread move_thread([&game]() {
        while (game.is_running()) {
            game.move_and_battle();
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    });


    std::thread battle_thread([&game]() {
        while (game.is_running()) {
            game.process_battles();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        game.process_battles(); 
    });

    auto start = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(30)) {
        game.print_map();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    game.stop();
    move_thread.join();
    battle_thread.join();

    game.print_survivors();
    game.save_to_file("final_state.txt");

    std::cout << "\nИгра завершена. Результаты сохранены в 'final_state.txt'.\n";
    return 0;
}