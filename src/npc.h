#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <iostream>

enum class Type
{
    Rogue,
    Knight,
    Elf
};

class NPC
{
public:
    std::string name;
    int x;
    int y;
    bool alive = true;
    NPC(std::string n, int xx, int yy) : name(std::move(n)), x(xx), y(yy) {}
    virtual ~NPC() = default;
    virtual Type type() const = 0;
    virtual int move_distance() const = 0;
    virtual int kill_distance() const = 0;
    void move(int max_x, int max_y);
    std::string toString() const;
};

class Rogue : public NPC
{
public:
    Rogue(std::string n, int xx, int yy) : NPC(n, xx, yy) {}
    Type type() const override;
    int move_distance() const override;
    int kill_distance() const override;
};
class Knight : public NPC
{
public:
    Knight(std::string n, int xx, int yy) : NPC(n, xx, yy) {}
    Type type() const override;
    int move_distance() const override;
    int kill_distance() const override;
};
class Elf : public NPC
{
public:
    Elf(std::string n, int xx, int yy) : NPC(n, xx, yy) {}
    Type type() const override;
    int move_distance() const override;
    int kill_distance() const override;
};

class NPCFactory
{
public:
    static std::shared_ptr<NPC> create(const std::string &type, const std::string &name, int x, int y);
    static std::shared_ptr<NPC> create(Type t, const std::string &name, int x, int y);
};
