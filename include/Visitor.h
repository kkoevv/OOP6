#pragma once
#include "npc.h"
#include "Bear.h"
#include "Werewolf.h"
#include "Rogue.h"

class FightVisitor : public IVisitor {
private:
    std::shared_ptr<NPC> attacker;
    
public:
    FightVisitor(std::shared_ptr<NPC> att) : attacker(att) {}
    
    // Когда Медведь защищается:
    bool visit(Bear& bear) override {
        // Разбойник убивает Медведя
        if (attacker->get_type() == NPC::Type::Rogue) {
            bear.fight_notify(attacker, false); 
            return true; // медведь умирает
        }
        return false;
    }
    
    // Когда Оборотень защищается:
    bool visit(Werewolf& werewolf) override {
        // Медведь убивает Оборотня
        if (attacker->get_type() == NPC::Type::Bear) {
            werewolf.fight_notify(attacker, false); 
            return true;  // Оборотень умирает
        }
        return false;
    }
    
    // Когда Разбойник защищается:
    bool visit(Rogue& rogue) override {
        // Оборотень убивает Разбойника
        if (attacker->get_type() == NPC::Type::Werewolf) {
            rogue.fight_notify(attacker, false); 
            return true;  // Разбойник умирает
        }
        return false;
    }
};