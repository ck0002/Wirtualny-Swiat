//
// Created by cypri on 26.03.2026.
//

#ifndef PROJEKT_WYSPA_ORGANISM_H
#define PROJEKT_WYSPA_ORGANISM_H

#include <iostream>

// Forward declaration - zapobiega pętli includowania plików (Circular Dependency)
class World;

/**
 * Abstrakcyjna klasa bazowa dla wszystkich bytów (Zwierząt i Roślin) w grze.
 * Narzuca wspólny interfejs polimorficzny i przechowuje podstawowe parametry przetrwania.
 */
class Organism {
protected:
    // --- 1. ATRYBUTY FIZYCZNE I STATYSTYKI ---
    int x;
    int y;
    int strength;
    int initiative;
    int age;

    // --- 2. STAN I KONTEKST ---
    // Flaga isDeadFlag zapobiega interakcjom z "duchami" przed ostatecznym usunięciem z wektora World
    bool isDeadFlag = false;
    World* world; // Wskaźnik na silnik gry - pozwala organizmowi analizować otoczenie (np. szukać wolnych pól)

public:
    Organism();
    Organism(int x, int y, int strength, int initiative);

    // Wirtualny destruktor - absolutnie niezbędny do prawidłowego usuwania klas pochodnych z wektora polimorficznego
    virtual ~Organism() = default;

    // ==============================================================================
    // --- INTERFEJS CORE ENGINE (Metody wymuszone dla każdego gatunku) ---
    // ==============================================================================
    virtual void action() = 0;
    virtual void collisions(Organism* other) = 0;
    virtual char draw() = 0;

    // ==============================================================================
    // --- AKCESORY (Gettery / Settery / Flagi) ---
    // ==============================================================================
    int getX() const { return x; }
    int getY() const { return y; }
    int getStrength() const { return strength; }
    int getInitiative() const { return initiative; }
    int getAge() const { return age; }
    bool isDead() const { return isDeadFlag; }

    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void setStrength(int newStrength) { strength = newStrength; }
    void setAge(int newAge) { age = newAge; }
    void setInitiative(int newInit) { initiative = newInit; }
    void setWorld(World* w) { world = w; }

    void die() { isDeadFlag = true; }
    void incrementAge() { age++; }

    // ==============================================================================
    // --- UMIEJĘTNOŚCI SPECJALNE (Domyślne zachowania, nadpisywane przez wybrane gatunki) ---
    // ==============================================================================
    virtual bool hasDeflectedAttack(Organism* attacker) { return false; }
    virtual bool isEscaping() { return false; }
    virtual bool isAnimal() const { return false; }

    // --- DIAGNOSTYKA ---
    friend std::ostream& operator<<(std::ostream& out, const Organism& o);
};

#endif //PROJEKT_WYSPA_ORGANISM_H