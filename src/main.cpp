#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <random>
#include <shared_mutex>
#include <algorithm>
#include <atomic>

#include "npc.h"

const int MAP_WIDTH = 100;
const int MAP_HEIGHT = 100;
const int NUM_NPCS = 50;
const int SIMULATION_DURATION_SECONDS = 30;

std::vector<std::shared_ptr<NPC>> npcs;
std::shared_mutex npcs_mutex;
std::mutex cout_mutex;

std::vector<std::pair<size_t, size_t>> fight_queue;
std::mutex fight_queue_mutex;

std::atomic<bool> simulation_running(true);

void print_map() {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << "\033[2J\033[1;1H";

    std::vector<std::vector<char>> map(MAP_HEIGHT, std::vector<char>(MAP_WIDTH, '.'));

    {
        std::shared_lock<std::shared_mutex> lock(npcs_mutex);
        for (const auto& npc : npcs) {
            if (npc->alive) {
                if (npc->x >= 0 && npc->x < MAP_WIDTH && npc->y >= 0 && npc->y < MAP_HEIGHT) {
                    char symbol = '?';
                    switch (npc->type()) {
                        case Type::Rogue: symbol = 'R'; break;
                        case Type::Knight: symbol = 'K'; break;
                        case Type::Elf: symbol = 'E'; break;
                    }
                    map[npc->y][npc->x] = symbol;
                }
            }
        }
    }

    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            std::cout << map[i][j];
        }
        std::cout << std::endl;
    }
}

void movement_thread_func() {
    while (simulation_running) {
        {
            std::unique_lock<std::shared_mutex> lock(npcs_mutex);
            for (size_t i = 0; i < npcs.size(); ++i) {
                if (npcs[i]->alive) {
                    npcs[i]->move(MAP_WIDTH - 1, MAP_HEIGHT - 1);
                }
            }

            for (size_t i = 0; i < npcs.size(); ++i) {
                if (!npcs[i]->alive) continue;
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (!npcs[j]->alive) continue;
                    
                    double dist = std::sqrt(std::pow(npcs[i]->x - npcs[j]->x, 2) + std::pow(npcs[i]->y - npcs[j]->y, 2));
                    if (dist <= npcs[i]->kill_distance() || dist <= npcs[j]->kill_distance()) {
                        std::lock_guard<std::mutex> fight_lock(fight_queue_mutex);
                        fight_queue.push_back({i, j});
                    }
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

bool kills(Type attacker, Type defender) {
    if (attacker == Type::Rogue && defender == Type::Elf) return true;
    if (attacker == Type::Elf && defender == Type::Knight) return true;
    if (attacker == Type::Knight && defender == Type::Rogue) return true;
    return false;
}

void fight_thread_func() {
    while (simulation_running) {
        std::vector<std::pair<size_t, size_t>> current_fights;
        {
            std::lock_guard<std::mutex> lock(fight_queue_mutex);
            current_fights.swap(fight_queue);
        }

        if (!current_fights.empty()) {
            std::unique_lock<std::shared_mutex> lock(npcs_mutex);
            for (const auto& fight : current_fights) {
                size_t i = fight.first;
                size_t j = fight.second;

                if (!npcs[i]->alive || !npcs[j]->alive) continue;

                if (kills(npcs[i]->type(), npcs[j]->type())) {
                    int attack = std::rand() % 6 + 1;
                    int defense = std::rand() % 6 + 1;
                    if (attack > defense) {
                        npcs[j]->alive = false;
                    }
                }
                
                if (kills(npcs[j]->type(), npcs[i]->type())) {
                    int attack = std::rand() % 6 + 1;
                    int defense = std::rand() % 6 + 1;
                    if (attack > defense) {
                        npcs[i]->alive = false;
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    for (int i = 0; i < NUM_NPCS; ++i) {
        int x = std::rand() % MAP_WIDTH;
        int y = std::rand() % MAP_HEIGHT;
        Type type = static_cast<Type>(std::rand() % 3);
        npcs.push_back(NPCFactory::create(type, "NPC_" + std::to_string(i), x, y));
    }

    std::thread movement_thread(movement_thread_func);
    std::thread fight_thread(fight_thread_func);

    auto start_time = std::chrono::steady_clock::now();
    while (std::chrono::steady_clock::now() - start_time < std::chrono::seconds(SIMULATION_DURATION_SECONDS)) {
        print_map();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    simulation_running = false;

    movement_thread.join();
    fight_thread.join();

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "Survivors:" << std::endl;
        for (const auto& npc : npcs) {
            if (npc->alive) {
                std::cout << npc->toString() << std::endl;
            }
        }
    }

    return 0;
}