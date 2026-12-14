//
// Created by cypri on 27.03.2026.
//

#include "Animal.h"
#include "World.h"
#include <cstdlib>
#include <cmath>

// ==============================================================================
// --- 1. CYKL ŻYCIA ---
// ==============================================================================

Animal::Animal() : Organism() {}

Animal::Animal(int x, int y, int strength) : Organism(x, y, strength, 0) {}

Animal::~Animal() {}

// ==============================================================================
// --- 2. SILNIK RUCHU (Przemieszczanie się i inicjacja interakcji) ---
// ==============================================================================

void Animal::action() {
    int move_x = 0;
    int move_y = 0;

    // Generowanie wektora ruchu. Losujemy kierunki [-1, 0, 1] w obu osiach.
    // Pętla do-while wymusza znalezienie prawidłowego wektora (odrzuca losowanie 0,0).
    do {
        move_x = round((std::rand() / (double)RAND_MAX) * 2.0 - 1.0);
        move_y = round((std::rand() / (double)RAND_MAX) * 2.0 - 1.0);
    } while (move_x == 0 && move_y == 0);

    int nx = this->x + move_x;
    int ny = this->y + move_y;

    // Walidacja czy nowy krok mieści się w granicach mapy
    if (world->isPositionValid(nx, ny)) {
        Organism* org = world->getOrganismAt(nx, ny);

        // KROK 1: Sprawdzenie pola docelowego
        if (org != nullptr && org != this && !org->isDead()) {
            // Delegacja logiki kolizji do obiektu broniącego się (org)
            org->collisions(this);

            // Jeśli po rozpatrzeniu kolizji (walki/trucizny) napastnik (this) nadal żyje,
            // i nie było to spotkanie tego samego gatunku, staje na nowym polu.
            if (!this->isDead() && org->draw() != this->draw()) {
                this->x = nx;
                this->y = ny;
            }
        } else {
            // KROK 2: Pole jest całkowicie puste - wykonujemy fizyczny ruch
            this->x = nx;
            this->y = ny;
        }
    }
}

// ==============================================================================
// --- 3. SYSTEM KOLIZJI (Logika Rozmnażania i Walki) ---
// ==============================================================================

void Animal::collisions(Organism* other) {
    // SCENARIUSZ A: Rozmnażanie (Ten sam gatunek)
    if (this->draw() == other->draw()) {

        // Balans ekosystemu: 50% szans na udane rozmnażanie zapobiega
        // tzw. "Wirusowi Klonów" (przeludnieniu planszy w kilku turach).
        if (rand() % 100 < 50) {
            int newX, newY;
            // Szukamy wolnego miejsca w sąsiedztwie rodzica
            if (world->is_Empty_around(this->getX(), this->getY(), newX, newY)) {

                // Użycie wzorca Factory Method do sklonowania właściwego gatunku
                Animal* newAnimal = this->spawnChild(newX, newY);
                world->addOrganism(newAnimal);

                world->add_log("Gatunek [" + std::string(1, this->draw()) + "] rozmnozyl sie na polu (" + std::to_string(newX) + "," + std::to_string(newY) + ")");
            }
        }
        return; // Zakończenie akcji - zwierzęta tego samego gatunku nie walczą ze sobą
    }

    // SCENARIUSZ B: Walka (Różne gatunki)
    // W tym bloku: 'this' to zawsze OBROŃCA, a 'other' to zawsze NAPASTNIK
    else {
        // 1. Zdolności pasywne obrońcy
        if (this->hasDeflectedAttack(other)) {
            world->add_log(std::string(1, this->draw()) + " odbil atak " + std::string(1, other->draw()));
            return;
        }

        if (this->isEscaping()) {
            world->add_log(std::string(1, this->draw()) + " uciekla przed walka z " + std::string(1, other->draw()));
            return;
        }

        // 2. Brutalne rozstrzygnięcie na podstawie atrybutu Siły (Strength)
        if (this->getStrength() > other->getStrength()) {
            other->die(); // Obrońca był silniejszy, napastnik ginie
            world->add_log(std::string(1, this->draw()) + " obronil sie i zabil " + std::string(1, other->draw()));
        }
        else if (this->getStrength() < other->getStrength()) {
            this->die(); // Napastnik był silniejszy, obrońca ginie
            world->add_log(std::string(1, other->draw()) + " zaatakowal i zabil " + std::string(1, this->draw()));
        }
        else {
            // Remis (Taka sama siła). Zgodnie z wytycznymi w większości przypadków napastnik ginie (chyba, że gatunek nadpisze tę logikę).
            other->die();
            world->add_log(std::string(1, this->draw()) + " obronil sie (w remisie) z " + std::string(1, other->draw()));
        }
    }
}