//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_TURTLE_H
#define PROJEKT_WYSPA_TURTLE_H

#include "../Animal.h"

class Turtle : public Animal {
protected:
    Animal* spawnChild(int newX, int newY) override;

public:
    Turtle(int x, int y);
    ~Turtle() override = default;

    char draw() override;

    // Nadpisujemy ruch (bo żółw jest wolny)
    void action() override;

    // Nadpisujemy obronę (bo żółw ma pancerz)
    bool hasDeflectedAttack(Organism* attacker) override;
};

#endif //PROJEKT_WYSPA_TURTLE_H