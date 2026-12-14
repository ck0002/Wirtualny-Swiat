//
// Created by cypri on 14.04.2026.
//

#include "Guarana.h"
#include "../World.h"

Guarana::Guarana(int x, int y) : Plant(x, y, 0) {}
char Guarana::draw() { return 'G'; }
Plant* Guarana::spawnChild(int newX, int newY) { return new Guarana(newX, newY); }

void Guarana::collisions(Organism* other) {
    // Podnosimy siłę napastnika o 3
    other->setStrength(other->getStrength() + 3);
    world->add_log(std::string(1, other->draw()) + " zjadl Guarane. Sila rosnie o 3!");
    this->die(); // Roślina zostaje zjedzona
}