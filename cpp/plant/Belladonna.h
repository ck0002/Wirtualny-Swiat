//
// Created by cypri on 14.04.2026.
//

#ifndef PROJEKT_WYSPA_BELLADONNA_H
#define PROJEKT_WYSPA_BELLADONNA_H
#include "../Plant.h"


class Belladonna : public Plant {
protected:
    Plant* spawnChild(int newX, int newY) override;
public:
    Belladonna(int x, int y);
    ~Belladonna() override = default;
    char draw() override;

    // Nadpisujemy kolizję, bo to trucizna
    void collisions(Organism* other) override;
};

#endif //PROJEKT_WYSPA_BELLADONNA_H