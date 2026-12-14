//
// Created by cypri on 9.04.2026.
//

#include "Plant.h"
#include "World.h"
#include <cstdlib> // Do funkcji rand()
#include <string>

// ==============================================================================
// --- 1. CYKL ŻYCIA ---
// ==============================================================================

// Konstruktor klasy bazowej flory. Inicjatywa jest sztywno zablokowana na wartości 0.
Plant::Plant(int x, int y, int strength, int spreadProbability)
    : Organism(x, y, strength, 0), spreadProbability(spreadProbability) {}

// ==============================================================================
// --- 2. SILNIK ROZWOJU (Autonomiczne rozsiewanie) ---
// ==============================================================================

void Plant::action() {
    // Weryfikacja szansy na rozsianie w bieżącej turze za pomocą generatora PRNG.
    // Losujemy wartość 0-99. Jeśli jest mniejsza niż spreadProbability (np. 1%), roślina rośnie.
    if ((std::rand() % 100) < spreadProbability) {

        int newX, newY;

        // Pytamy menedżera przestrzeni (World), czy w sąsiedztwie jest puste pole.
        if (world->is_Empty_around(this->getX(), this->getY(), newX, newY)) {

            // Polimorficzna produkcja nasion (Factory Method).
            // Wywołujemy konkretny konstruktor gatunku, który dziedziczy po Plant.
            Plant* newPlant = this->spawnChild(newX, newY);
            world->addOrganism(newPlant);

            // Diagnostyka: użyliśmy this->draw(), aby precyzyjnie zalogować, KTO się rozsiał
            world->add_log("Gatunek [" + std::string(1, this->draw()) + "] rozsial sie na polu (" + std::to_string(newX) + "," + std::to_string(newY) + ")");
        }
    }
}

// ==============================================================================
// --- 3. SYSTEM KOLIZJI (Pasywna konsumpcja) ---
// ==============================================================================

void Plant::collisions(Organism* other) {
    // Domyślne zachowanie flory w łańcuchu pokarmowym: bezwarunkowa śmierć.
    // UWAGA ARCHITEKTONICZNA: Rośliny specjalne (np. Wilcze Jagody, Guarana)
    // nadpiszą tę metodę (override) we własnych plikach, dodając efekty trucizny lub wzmocnienia.

    this->die();

    // Diagnostyka: Logujemy dokładne literki uczestników zdarzenia
    world->add_log("Gatunek [" + std::string(1, other->draw()) + "] zjadl rosline [" + std::string(1, this->draw()) + "]");
}