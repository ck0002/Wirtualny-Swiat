//
// Created by cypri on 11.04.2026.
//

#include "Grass.h"

// Trawa ma siłę 0. Możemy zostawić domyślną szansę na rozsianie (np. 5%)
Grass::Grass(int x, int y) : Plant(x, y, 0) {
}

char Grass::draw() {
    return 'T'; // Znak trawy na mapie
}

Plant* Grass::spawnChild(int newX, int newY) {
    // Kiedy roślina z klasy bazowej wylosuje udane rozmnożenie,
    // wywoła tę funkcję, a Trawa po prostu zwróci nową Trawę!
    return new Grass(newX, newY);
}