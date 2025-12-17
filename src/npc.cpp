#include "npc.h"
#include <sstream>
#include <random>
#include <algorithm>

std::string NPC::toString() const
{
    std::ostringstream ss;
    ss << (type() == Type::Rogue ? "Rogue" : type() == Type::Knight ? "Knight"
                                                                    : "Elf")
       << " " << name << " " << x << " " << y;
    return ss.str();
}

void NPC::move(int max_x, int max_y)
{
    int dx = std::rand() % (2 * move_distance() + 1) - move_distance();
    int dy = std::rand() % (2 * move_distance() + 1) - move_distance();

    x = std::clamp(x + dx, 0, max_x);
    y = std::clamp(y + dy, 0, max_y);
}

Type Rogue::type() const { return Type::Rogue; }
int Rogue::move_distance() const { return 10; }
int Rogue::kill_distance() const { return 10; }

Type Knight::type() const { return Type::Knight; }
int Knight::move_distance() const { return 30; }
int Knight::kill_distance() const { return 10; }

Type Elf::type() const { return Type::Elf; }
int Elf::move_distance() const { return 10; }
int Elf::kill_distance() const { return 50; }

std::shared_ptr<NPC> NPCFactory::create(const std::string &type, const std::string &name, int x, int y)
{
    if (type == "Rogue")
        return std::make_shared<Rogue>(name, x, y);
    if (type == "Knight")
        return std::make_shared<Knight>(name, x, y);
    if (type == "Elf")
        return std::make_shared<Elf>(name, x, y);
    return nullptr;
}

std::shared_ptr<NPC> NPCFactory::create(Type t, const std::string &name, int x, int y)
{
    if (t == Type::Rogue)
        return std::make_shared<Rogue>(name, x, y);
    if (t == Type::Knight)
        return std::make_shared<Knight>(name, x, y);
    return std::make_shared<Elf>(name, x, y);
}
