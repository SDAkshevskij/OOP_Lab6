#pragma once
#include "npc.hpp"
#include "point.h"

struct Druid : public NPC
{
    Druid(std::string& name, Point position);
    Druid(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Druid> other) override;
    bool fight(std::shared_ptr<Ork> other) override;
    bool fight(std::shared_ptr<Slaver> other) override;
    friend std::ostream &operator<<(std::ostream &os, Druid &druid);
};