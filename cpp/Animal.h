//
// Created by cypri on 27.03.2026.
//

#ifndef PROJEKT_WYSPA_ANIMAL_H
#define PROJEKT_WYSPA_ANIMAL_H

#include "Organism.h"

/**
 * Pośrednia klasa abstrakcyjna dla wszystkich mobilnych jednostek na planszy.
 * Implementuje ujednoliconą, domyślną logikę poruszania się (action)
 * oraz rozstrzygania spotkań, czyli walki i rozmnażania (collisions).
 */
class Animal : public Organism {
protected:
    // ==============================================================================
    // --- WZORZEC FACTORY METHOD (Klonowanie polimorficzne) ---
    // ==============================================================================
    // Wymusza na konkretnych gatunkach dostarczenie mechanizmu własnej reprodukcji.
    // Używane w domyślnej logice collisions() podczas spotkania tego samego gatunku.
    virtual Animal* spawnChild(int newX, int newY) = 0;

public:
    // ==============================================================================
    // --- CYKL ŻYCIA ---
    // ==============================================================================
    Animal();
    Animal(int x, int y, int strength);
    ~Animal() override; // Używamy 'override', aby potwierdzić nadpisanie wirtualnego destruktora

    // ==============================================================================
    // --- IMPLEMENTACJA INTERFEJSU SILNIKA ---
    // ==============================================================================

    // Domyślny ruch przestrzenny (losowy krok o 1 pole w dowolnym kierunku)
    void action() override;

    // Domyślna logika interakcji (rozstrzyganie starć na śmierć i życie lub pączkowanie)
    void collisions(Organism* other) override;

    // Szybki identyfikator typu w locie (przydatny np. gdy roślina musi wiedzieć, co na nią weszło)
    bool isAnimal() const override { return true; }
};

#endif //PROJEKT_WYSPA_ANIMAL_H