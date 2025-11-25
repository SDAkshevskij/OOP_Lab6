#pragma once

#include <iostream>
#include <memory>
#include <cstring>
#include <string>
#include <set>
#include <math.h>
#include <vector>
#include "point.h"

struct NPC;
struct Druid;
struct Ork;
struct Slaver;
using set_t = std::set<std::shared_ptr<NPC>>;

enum NpcType
{
    Unknown = 0,
    DruidType = 1,
    OrkType = 2,
    SlaverType = 3
};

struct IFightObserver{
    virtual void on_fight(const std::shared_ptr<NPC> attacker,const std::shared_ptr<NPC> defender,bool win) = 0;
};

class FightVisitor {
    private:
        std::shared_ptr<NPC> attacker;
    public:
        FightVisitor(std::shared_ptr<NPC> atk) : attacker(atk) {}
        virtual ~FightVisitor() = default;
        bool visit(std::shared_ptr<Druid> desman);
        bool visit(std::shared_ptr<Ork> bittern);
        bool visit(std::shared_ptr<Slaver> bear);
};

struct NPC : public std::enable_shared_from_this<NPC>
{
    NpcType type;
    Point position;
    std::string name;
    std::vector<std::shared_ptr<IFightObserver>> observers;

    NPC(NpcType t, std::string& name, Point position);
    NPC(NpcType t, std::istream &is);

    void subscribe(std::shared_ptr<IFightObserver>observer );
    void fight_notify(const std::shared_ptr<NPC> defender,bool win);
    virtual bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;

    virtual bool accept(std::shared_ptr<NPC> attacker) = 0;
    virtual bool fight(std::shared_ptr<Druid> other) = 0;
    virtual bool fight(std::shared_ptr<Ork> other) = 0;
    virtual bool fight(std::shared_ptr<Slaver> other) = 0;
    virtual void print() = 0;

    virtual void save(std::ostream &os);

    friend std::ostream &operator<<(std::ostream &os, NPC &npc);
};