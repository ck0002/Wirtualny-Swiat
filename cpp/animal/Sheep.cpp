//
// Created by cypri on 13.04.2026.
//

#include "Sheep.h"

// Owca ma siłę 4 i inicjatywę 4
Sheep::Sheep(int x, int y) : Animal(x, y, 4) {
    this->initiative = 4;
}
char Sheep::draw() { return 'O'; } // O jak Owca
Animal* Sheep::spawnChild(int newX, int newY) {
    return new Sheep(newX, newY);
}