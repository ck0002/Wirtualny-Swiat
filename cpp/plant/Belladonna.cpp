//
// Created by cypri on 14.04.2026.
//

#include "Belladonna.h"
#include "../World.h"

Belladonna::Belladonna(int x, int y) : Plant(x, y, 99) {}
char Belladonna::draw() { return 'J'; } // J jak Jagody
Plant* Belladonna::spawnChild(int newX, int newY) { return new Belladonna(newX, newY); }

void Belladonna::collisions(Organism* other) {
    other->die(); // Zabijamy atakującego
    world->add_log(std::string(1, other->draw()) + " zjadl Wilcze Jagody i zginal!");
    this->die();  // Roślina też ginie, bo została wdeptana/zjedzona
}