//
// Created by cypri on 26.03.2026.
//

#include "Organism.h"

// ==============================================================================
// --- 1. CYKL ŻYCIA (KONSTRUKTORY) ---
// ==============================================================================

// Konstruktor domyślny - inicjalizacja bezpiecznego stanu zerowego.
// Zapobiega występowaniu tzw. "śmieciowych wartości" w pamięci przed przypisaniem cech.
Organism::Organism()
    : x(0), y(0), strength(0), initiative(0), age(0), world(nullptr), isDeadFlag(false) {}

// Konstruktor parametryczny - używany przez fabryki obiektów (np. narodziny nowego gatunku).
// Wiek oraz flaga śmierci są zawsze twardo resetowane, niezależnie od statystyk rodzica.
Organism::Organism(int x, int y, int strength, int initiative)
    : x(x), y(y), strength(strength), initiative(initiative), age(0), world(nullptr), isDeadFlag(false) {}

// ==============================================================================
// --- 2. NARZĘDZIA DIAGNOSTYCZNE ---
// ==============================================================================

// Przeciążenie operatora strumieniowego.
// Pozwala na łatwe zrzucanie stanu obiektu bezpośrednio do logów lub konsoli
// przy użyciu standardowego std::cout << *organizm.
std::ostream& operator<<(std::ostream& out, const Organism& o) {
    out << "Pozycja: (" << o.x << "," << o.y << "), Sila: " << o.strength;
    return out;
}