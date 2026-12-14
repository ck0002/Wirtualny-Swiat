//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_FOX_H
#define PROJEKT_WYSPA_FOX_H

#include "../Animal.h"

class Fox : public Animal {
protected:
    Animal* spawnChild(int newX, int newY) override;

public:
    Fox(int x, int y);
    ~Fox() override = default;

    char draw() override;
    void action() override; // Nadpisujemy ruch!
};

#endif //PROJEKT_WYSPA_FOX_H