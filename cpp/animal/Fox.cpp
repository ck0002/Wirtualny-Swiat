//
// Created by cypri on 11.04.2026.
//

#include "Fox.h"
#include "../World.h"
#include <vector>
#include <cstdlib>

Fox::Fox(int x, int y) : Animal(x, y, 3) {
    this->initiative = 7;
}

char Fox::draw() {
    return 'L'; // L jak Lis
}

Animal* Fox::spawnChild(int newX, int newY) {
    return new Fox(newX, newY);
}

void Fox::action() {
    std::vector<std::pair<int, int>> safeSpots;

    // Sprawdzamy 8 kierunków
    int dx[] = { 0,  0, -1,  1, -1,  1, -1,  1 };
    int dy[] = {-1,  1,  0,  0, -1, -1,  1,  1 };

    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // Czy pole w ogóle istnieje na mapie?
        if (world->isPositionValid(nx, ny)) {
            Organism* org = world->getOrganismAt(nx, ny);

            // Pole jest bezpieczne, jeśli jest puste (nullptr)
            // ALBO jeśli stojący tam organizm ma siłę mniejszą/równą sile Lisa
            if (org == nullptr || org->getStrength() <= this->getStrength()) {
                safeSpots.push_back({nx, ny});
            }
        }
    }

    // Jeśli znalazł chociaż jedno bezpieczne pole, to losuje na które wejść
    if (!safeSpots.empty()) {
        int randomIndex = std::rand() % safeSpots.size();
        this->x = safeSpots[randomIndex].first;
        this->y = safeSpots[randomIndex].second;
    }
    // Jeśli wektor jest pusty (jest otoczony przez same niedźwiedzie/wilki), Lis stoi w miejscu!
}