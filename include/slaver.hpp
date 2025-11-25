#pragma once
#include "npc.hpp"
#include "point.h"

struct Slaver : public NPC
{
    Slaver(std::string& name, Point position);
    Slaver(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Druid> other) override;
    bool fight(std::shared_ptr<Ork> other) override;
    bool fight(std::shared_ptr<Slaver> other) override;
    friend std::ostream &operator<<(std::ostream &os, Slaver &slaver);
};