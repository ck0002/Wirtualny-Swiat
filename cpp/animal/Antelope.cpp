//
// Created by cypri on 11.04.2026.
//

#include "Antelope.h"
#include "../World.h"
#include <vector>
#include <cstdlib>

Antelope::Antelope(int x, int y) : Animal(x, y, 4) {
    this->initiative = 4;
}

char Antelope::draw() { return 'A'; }

Animal* Antelope::spawnChild(int newX, int newY) {
    return new Antelope(newX, newY);
}

void Antelope::action() {
    std::vector<std::pair<int, int>> possibleMoves;
    int dx[] = { 0,  0, -1,  1, -1,  1, -1,  1 };
    int dy[] = {-1,  1,  0,  0, -1, -1,  1,  1 };

    // Szukamy pól w odległości 2 kroków
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i] * 2; // Mnożymy krok razy 2!
        int ny = y + dy[i] * 2;

        if (world->isPositionValid(nx, ny)) {
            possibleMoves.push_back({nx, ny});
        }
    }

    if (!possibleMoves.empty()) {
        int randomIndex = std::rand() % possibleMoves.size();
        this->x = possibleMoves[randomIndex].first;
        this->y = possibleMoves[randomIndex].second;
    }
}

bool Antelope::isEscaping() {
    // 50% szans na ucieczkę
    if (std::rand() % 100 < 50) {
        int nx, ny;
        // Szukamy wolnego pola do ucieczki
        if (world->is_Empty_around(this->x, this->y, nx, ny)) {
            // Przeskakujemy na wolne pole i ogłaszamy sukces ucieczki
            this->x = nx;
            this->y = ny;
            return true;
        }
    }
    return false; // Jeśli losowanie się nie powiodło lub nie ma gdzie uciec - walczymy!
}