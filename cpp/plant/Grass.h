//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_GRASS_H
#define PROJEKT_WYSPA_GRASS_H


#include "../Plant.h"

class Grass : public Plant {
protected:
    // Implementacja czysto wirtualnej metody z klasy Plant
    Plant* spawnChild(int newX, int newY) override;

public:
    Grass(int x, int y);
    ~Grass() override = default;

    char draw() override;
    virtual bool isEscaping() { return false; }
};

#endif //PROJEKT_WYSPA_GRASS_H