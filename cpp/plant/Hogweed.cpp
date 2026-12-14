//
// Created by cypri on 14.04.2026.
//

#include "Hogweed.h"
#include "../World.h"
#include <string>

// ==============================================================================
// --- 1. CYKL ŻYCIA I POLIMORFIZM ---
// ==============================================================================

// Konstruktor. Siła ustawiona na 10, chociaż w przypadku Barszczu statystyka ta
// jest drugorzędna, ponieważ roślina i tak zabija bezwarunkowo za pomocą metody die().
Hogweed::Hogweed(int x, int y) : Plant(x, y, 10) {}

char Hogweed::draw() {
    return 'B';
}

Plant* Hogweed::spawnChild(int newX, int newY) {
    return new Hogweed(newX, newY);
}

// ==============================================================================
// --- 2. SYSTEM KOLIZJI (Bezpośredni kontakt) ---
// ==============================================================================

void Hogweed::collisions(Organism* other) {
    // Nadpisanie domyślnego, pasywnego zachowania flory z klasy Plant.
    // Barszcz Sosnowskiego to roślina silnie trująca - natychmiast zabija napastnika.
    other->die();
    world->add_log("Gatunek [" + std::string(1, other->draw()) + "] dotknal Barszczu Sosnowskiego i zginal!");

    // Sama roślina jednak ulega zniszczeniu (zostaje zdeptana/zjedzona w trakcie aktu)
    this->die();
}

// ==============================================================================
// --- 3. AKCJA SPECJALNA (Obrażenia obszarowe - AoE) ---
// ==============================================================================

void Hogweed::action() {
    // Tablice wektorów pokrywające pełne sąsiedztwo (8 pól wokół rośliny, Moore neighborhood)
    int dx[] = { 0,  0, -1,  1, -1,  1, -1,  1 };
    int dy[] = {-1,  1,  0,  0, -1, -1,  1,  1 };

    // --- Faza 1: Emisja toksycznych oparów ---
    for (int i = 0; i < 8; ++i) {
        int nx = this->x + dx[i];
        int ny = this->y + dy[i];

        if (world->isPositionValid(nx, ny)) {
            Organism* org = world->getOrganismAt(nx, ny);

            // Mechanizm identyfikacji sojuszników: Używamy wirtualnej flagi isAnimal(),
            // aby opary zabijały TYLKO zwierzęta. Dzięki temu Barszcz nie niszczy innych roślin.
            if (org != nullptr && !org->isDead() && org->isAnimal()) {
                org->die();
                world->add_log("Barszcz Sosnowskiego zabil oparami gatunek [" + std::string(1, org->draw()) + "]");
            }
        }
    }

    // --- Faza 2: Domyślny rozwój rośliny ---
    // Wywołanie metody z klasy bazowej (Plant). Zamiast kopiować kod odpowiedzialny
    // za losowanie szansy na rozsiewanie, po prostu delegujemy to zadanie "wyżej".
    Plant::action();
}