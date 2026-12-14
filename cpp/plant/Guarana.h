//
// Created by cypri on 14.04.2026.
//

#ifndef PROJEKT_WYSPA_GUARANA_H
#define PROJEKT_WYSPA_GUARANA_H
#include "../Plant.h"


class Guarana : public Plant {
protected:
    Plant* spawnChild(int newX, int newY) override;
public:
    Guarana(int x, int y);
    ~Guarana() override = default;
    char draw() override;

    // Nadpisujemy kolizję, bo Guarana to "power-up"
    void collisions(Organism* other) override;
};

#endif //PROJEKT_WYSPA_GUARANA_H