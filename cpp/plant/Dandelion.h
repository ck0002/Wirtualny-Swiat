//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_DANDELION_H
#define PROJEKT_WYSPA_DANDELION_H


#include "../Plant.h"

class Dandelion : public Plant {
protected:
    Plant* spawnChild(int newX, int newY) override;

public:
    Dandelion(int x, int y);
    ~Dandelion() override = default;

    char draw() override;
    void action() override; // Nadpisujemy akcję
};
#endif //PROJEKT_WYSPA_DANDELION_H