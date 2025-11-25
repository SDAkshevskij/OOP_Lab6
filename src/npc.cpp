#include "../include/npc.hpp"

NPC::NPC(NpcType t, std::string& name, Point position) : type(t), name(name), position(position) {}
NPC::NPC(NpcType t, std::istream &is) : type(t) {
    is >> name;
    is >> position;
}

bool FightVisitor::visit(std::shared_ptr<Druid> desman) {
    return attacker->fight(desman);
}

bool FightVisitor::visit(std::shared_ptr<Ork> bittern) {
    return attacker->fight(bittern);
}

bool FightVisitor::visit(std::shared_ptr<Slaver> bear) {
    return attacker->fight(bear);
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers)
        o->on_fight(shared_from_this(), defender, win);
}

bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    return position.getDistTo(other->position) <= distance;
}

void NPC::save(std::ostream &os) {
    os << name << " " << position.getX() << " " << position.getY() << std::endl;
}

std::ostream &operator<<(std::ostream &os, NPC &npc) {
    os << "name: " << npc.name << " { " << npc.position << " }";
    return os;
}