//
// Created by cypri on 14.04.2026.
//

#include "Human.h"
#include "World.h"

// ==============================================================================
// --- 1. CYKL ŻYCIA ---
// ==============================================================================

// Konstruktor Człowieka. Dziedziczy po Animal, twardo ustawiając Siłę (5).
// Inicjatywa dla Człowieka wynosi 4 (zgodnie ze specyfikacją projektu).
Human::Human(int x, int y) : Animal(x, y, 5), dx(0), dy(0), abilityDuration(0), abilityCooldown(0) {
    this->initiative = 4;
}

char Human::draw() {
    return 'C';
}

Animal* Human::spawnChild(int newX, int newY) {
    // Architektoniczny bezpiecznik: Gracz to unikalny byt na planszy (Singleton-like).
    // Nawet jeśli w innej części kodu wymuszono by kolizję klonującą, ta metoda to zablokuje.
    return nullptr;
}

// ==============================================================================
// --- 2. API KONTROLERA I ZARZĄDZANIE UMIEJĘTNOŚCIĄ ---
// ==============================================================================

void Human::setNextMove(int dx, int dy) {
    // Zapisanie intencji ruchu (Input Buffering). Ruch wykona się dopiero w action().
    this->dx = dx;
    this->dy = dy;
}

void Human::activateAbility() {
    // Maszyna Stanów: Przejście do stanu "Aktywna" jest możliwe tylko ze stanu "Gotowa" (oba liczniki 0).
    if (abilityDuration == 0 && abilityCooldown == 0) {
        abilityDuration = 5;
        world->add_log("Tarcza Alzura zostala aktywowana na 5 tur!");
    } else {
        world->add_log("Nie mozna teraz aktywowac Tarczy Alzura!");
    }
}

// ==============================================================================
// --- 3. SILNIK RUCHU I LOGIKA TURY ---
// ==============================================================================

void Human::action() {
    // KROK 1: Aktualizacja Maszyny Stanów (Tarcza Alzura)
    if (abilityDuration > 0) {
        abilityDuration--;
        if (abilityDuration == 0) {
            abilityCooldown = 5; // Tarcza gaśnie, natychmiastowo uruchamiamy czas odnowienia
            world->add_log("Tarcza Alzura przestala dzialac!");
        }
        else {
            // Łączenie stringów w C++ za pomocą operatora '+' oraz std::to_string()
            world->add_log("Tarcza Alzura jest aktywna jeszcze przez " + std::to_string(abilityDuration) + " tur.");
        }
    } else if (abilityCooldown > 0) {
        abilityCooldown--; // Proces chłodzenia umiejętności
    }

    // KROK 2: Realizacja zbuforowanego ruchu gracza
    if (dx != 0 || dy != 0) {
        int nx = this->x + dx;
        int ny = this->y + dy;

        // Weryfikacja granic mapy
        if (world->isPositionValid(nx, ny)) {

            // Wzorce bezpieczeństwa: NAJPIERW sprawdzamy pole, POTEM ewentualnie się ruszamy.
            Organism* org = world->getOrganismAt(nx, ny);

            if (org != nullptr && org != this && !org->isDead()) {
                // To OBROŃCA przetwarza kolizję (np. aktywuje truciznę)
                org->collisions(this);
            }

            // Po przetworzeniu ewentualnej kolizji, stajemy na nowym polu (chyba że zginęliśmy).
            if (!this->isDead()) {
                this->x = nx;
                this->y = ny;
            }
        }

        // KROK 3: Czyszczenie bufora
        // Zapobiega to automatycznemu chodzeniu w tym samym kierunku w kolejnej turze.
        dx = 0;
        dy = 0;
    }
}

// ==============================================================================
// --- 4. ZDOLNOŚCI PASYWNE / OBRONNE ---
// ==============================================================================

bool Human::hasDeflectedAttack(Organism* attacker) {
    // Nadpisanie wirtualnej metody z Organism. Podpinamy tu mechanikę Tarczy Alzura.
    if (abilityDuration > 0) {

        int freeX, freeY;

        // Mechanika odpychania: Szukamy wolnego pola wokół Człowieka (OBROŃCY)
        if (world->is_Empty_around(this->x, this->y, freeX, freeY)) {
            attacker->setX(freeX);
            attacker->setY(freeY);
            world->add_log("Tarcza Alzura odepchnela " + std::string(1, attacker->draw()) + " na pole (" + std::to_string(freeX) + "," + std::to_string(freeY) + ")!");
        } else {
            // Sytuacja brzegowa: Brak miejsca. Atak po prostu spala na panewce.
            world->add_log("Tarcza Alzura odbila atak " + std::string(1, attacker->draw()) + "!");
        }

        // Zwrócenie true natychmiast przerywa pętlę walki w metodzie Animal::collisions.
        return true;
    }

    // Tarcza wyłączona - brak specjalnej obrony.
    return false;
}