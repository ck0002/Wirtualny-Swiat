//
// Created by cypri on 13.04.2026.
//

#ifndef PROJEKT_WYSPA_SHEEP_H
#define PROJEKT_WYSPA_SHEEP_H
#include "../Animal.h"

class Sheep : public Animal {
protected:
    Animal* spawnChild(int newX, int newY) override;
public:
    Sheep(int x, int y);
    ~Sheep() override = default;
    char draw() override;
};
#endif //PROJEKT_WYSPA_SHEEP_H